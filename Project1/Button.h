#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <vector>
#include <memory>
class Button : public sf::Drawable {
public:
    Button(const std::wstring & text,
        const sf::Font& font,
        const sf::Vector2f& size = sf::Vector2f(200.f, 50.f),
        const sf::Vector2f& pos = sf::Vector2f(0.f, 0.f),
        unsigned int charSize = 20);
    ~Button() override;
    // 复制构造函数
    Button(const Button& other);

    // 移动构造函数
    Button(Button&& other) noexcept;

    // 复制赋值运算符
    Button& operator=(const Button& other);

    // 移动赋值运算符
    Button& operator=(Button&& other) noexcept;
    void setPosition(const sf::Vector2f& pos);
    void setCallback(std::function<void()> callback);
    void setColors(const sf::Color& normal,
        const sf::Color& hover,
        const sf::Color& textColor);
    void setVisible(bool visible);
	void setShouldClear(bool shouldClear) { m_shouldClear = shouldClear; }
    void setFont(const sf::Font& font);\
		bool getShouldClear() const { return m_shouldClear; }
    void autoResizeToText();

    // 在事件循环里调用
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    bool isValid() const;
private:
    static constexpr uint32_t MAGIC_NUMBER = 0xDEADBEEF;
    uint32_t magic = MAGIC_NUMBER;
    sf::RectangleShape m_rect;
    sf::Text           m_text;
    sf::Color          m_normalColor;
    sf::Color          m_hoverColor;
    bool               m_hover = false;
    bool               m_visible;
    bool               m_shouldClear = false;
    sf::Vector2f       m_position;
	sf::Vector2f       m_size;
    std::function<void()> m_callback;
};
class ButtonManager {
public:
    void addButton(const Button& button, std::function<void()> callback);
    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void draw(sf::RenderTarget& target) const;
	bool hasButtons() const { return !buttons.empty(); } // 检查是否有按钮
    void clear(); // 清空所有按钮
    void setVisible(bool visible); // 控制所有按钮显示/隐藏
	void setFont(const sf::Font& font); // 设置所有按钮字体
	const std::vector<std::pair<std::unique_ptr<Button>, std::function<void()>>>& getButtons() const { return buttons; }
private:
    std::vector<std::pair<std::unique_ptr<Button>, std::function<void()>>> buttons;
	bool shouldClear = false; // 标记是否需要清空按钮列表
};