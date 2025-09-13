#include "Button.h"
#include <iostream>
Button::Button(const std::wstring & text,
    const sf::Font& font,
    const sf::Vector2f& size,
    const sf::Vector2f& pos,
    unsigned int charSize)
    : m_rect(size), m_text(font, text, charSize), m_size(size) {
    setPosition(pos);
    setColors(sf::Color::Blue, sf::Color::Cyan, sf::Color::White);
    m_rect.setOutlineThickness(2.f);
    m_rect.setOutlineColor(sf::Color::White);
    setVisible(true);
}
Button::~Button() {
	m_callback = nullptr;
}
Button::Button(const Button& other)
    : m_rect(other.m_rect),
    m_text(other.m_text),
    m_position(other.m_position),
    m_size(other.m_size),
    m_normalColor(other.m_normalColor),
    m_hoverColor(other.m_hoverColor),
    m_hover(other.m_hover),
    m_visible(other.m_visible) {
    // 注意：std::function 通常可以安全复制
    if (other.m_callback) {
        m_callback = other.m_callback;
    }
}

Button::Button(Button&& other) noexcept
    : m_rect(std::move(other.m_rect)),
    m_text(std::move(other.m_text)),
    m_position(std::move(other.m_position)),
    m_size(std::move(other.m_size)),
    m_normalColor(std::move(other.m_normalColor)),
    m_hoverColor(std::move(other.m_hoverColor)),
    m_hover(other.m_hover),
    m_visible(other.m_visible),
    m_callback(std::move(other.m_callback)) {
}

Button& Button::operator=(const Button& other) {
    if (this != &other) {
        m_rect = other.m_rect;
        m_text = other.m_text;
        m_position = other.m_position;
        m_size = other.m_size;
        m_normalColor = other.m_normalColor;
        m_hoverColor = other.m_hoverColor;
        m_hover = other.m_hover;
        m_visible = other.m_visible;
        m_callback = other.m_callback;
    }
    return *this;
}

Button& Button::operator=(Button&& other) noexcept {
    if (this != &other) {
        m_rect = std::move(other.m_rect);
        m_text = std::move(other.m_text);
        m_position = std::move(other.m_position);
        m_size = std::move(other.m_size);
        m_normalColor = std::move(other.m_normalColor);
        m_hoverColor = std::move(other.m_hoverColor);
        m_hover = other.m_hover;
        m_visible = other.m_visible;
        m_callback = std::move(other.m_callback);
    }
    return *this;
}
void Button::setPosition(const sf::Vector2f& pos) {
    m_rect.setPosition(pos);
    m_position = pos;
    // 替代方法：使用字符大小和字符串长度估算文本尺寸
    unsigned int charSize = m_text.getCharacterSize();
    std::wstring text = m_text.getString().toWideString();

    // 估算文本宽度（假设平均字符宽度为字符大小的1倍）
    float estimatedWidth = text.length() * charSize * 1.f;
    float estimatedHeight = charSize;

    // 设置文本原点为估算的中心点
    m_text.setOrigin(sf::Vector2f(estimatedWidth / 2.f, estimatedHeight / 2.f));

    // 计算按钮中心位置
    sf::Vector2f center(
        pos.x + m_rect.getSize().x / 2.f,
        pos.y + m_rect.getSize().y / 2.f
    );

    // 设置文本位置
    m_text.setPosition(center);
}

void Button::setCallback(std::function<void()> callback) {
    m_callback = std::move(callback);
}

void Button::setColors(const sf::Color& normal,
    const sf::Color& hover,
    const sf::Color& textColor) {
    m_normalColor = normal;
    m_hoverColor = hover;
    m_text.setFillColor(textColor);
}

void Button::setVisible(bool visible) {
    m_visible = visible;
}
void Button::setFont(const sf::Font& font) {
    m_text.setFont(font);
}
void Button::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    const auto mousePos = sf::Mouse::getPosition(window);
    const auto worldPos = window.mapPixelToCoords(mousePos);
    bool inside = false;
    try {
        inside = (worldPos.x >= m_position.x) &&
            (worldPos.x <= m_position.x + m_size.x) &&
            (worldPos.y >= m_position.y) &&
            (worldPos.y <= m_position.y + m_size.y);
    }
    catch (...) {
        std::cerr << "Exception in coordinate comparison!" << std::endl;
        return;
    }
    if (!m_visible)return;
    if (event.is<sf::Event::MouseMoved>()) {
        m_hover = inside;
        m_rect.setFillColor(m_hover ? m_hoverColor : m_normalColor);
    }

    if (event.is<sf::Event::MouseButtonPressed>()) {
        if (inside) {
            // 关键修复：检查回调是否有效
            if (m_callback) {
                try {
                    m_callback();
                }
                catch (const std::exception& e) {
                    std::cerr << "Button callback error: " << e.what() << std::endl;
                    // 可以选择清除无效的回调
                    m_callback = nullptr;
                }
            }
            else {
                std::cout << "Warning: Button callback is null" << std::endl;
            }
        }
    }
}

void Button::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(m_rect, states);
    target.draw(m_text, states);
}
bool Button::isValid() const {
    if (magic != MAGIC_NUMBER) {
        std::cerr << "Button memory corrupted!" << std::endl;
        return false;
    }

    if (std::isnan(m_position.x) || std::isnan(m_position.y) ||
        std::isnan(m_size.x) || std::isnan(m_size.y)) {
        std::cerr << "Button has invalid position or size!" << std::endl;
        return false;
    }

    return true;
}
void Button::autoResizeToText() {
    auto bounds = m_text.getLocalBounds();
    m_rect.setSize(bounds.size + sf::Vector2f(40.f,20.f));
}
void ButtonManager::addButton(const Button& button, std::function<void()> callback) {
    try {
        // 创建按钮的副本
        auto newButton = std::make_unique<Button>(button);
        newButton->setCallback(callback);

        // 预留空间以避免重新分配
        if (buttons.capacity() == buttons.size()) {
            buttons.reserve(buttons.capacity() + 10);
        }

        buttons.emplace_back(std::move(newButton), callback);
        std::cout << "Button added, total: " << buttons.size() << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Error adding button: " << e.what() << std::endl;
    }
}

void ButtonManager::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    for (auto& [btn, callback] : buttons) {
        if (btn && btn->isValid()) {
            btn->handleEvent(event, window);
        }
        else {
            std::cerr << "Invalid button detected, removing..." << std::endl;
			btn->setShouldClear(true);
        }
    }
    for (auto& [btn, _] : buttons) {
        if (btn->getShouldClear()) {
            buttons.erase(std::remove_if(buttons.begin(), buttons.end(),
                [](const auto& pair) { return pair.first->getShouldClear(); }),
				buttons.end());
            break;
		}
    }
}

void ButtonManager::draw(sf::RenderTarget& target) const {
    for (const auto& [btn, _] : buttons) {
        btn->draw(target, sf::RenderStates::Default);
    }
}

void ButtonManager::clear() {
	for (auto& [btn, _] : buttons) {
        btn->setShouldClear(true);
	}
}

void ButtonManager::setVisible(bool visible) {
    for (auto& [btn, _] : buttons) {
        btn->setVisible(visible);
    }
}
void ButtonManager::setFont(const sf::Font& font) {
    for (auto& [btn, _] : buttons) {
        btn->setFont(font);
    }
}
