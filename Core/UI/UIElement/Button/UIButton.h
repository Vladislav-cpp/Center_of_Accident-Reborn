#pragma once
#include "UIElement.h"
#include "UIButtonContext.h"
#include "StatesData.h"

#include <typeindex>
#include <unordered_map>
#include <optional>
#include <memory>
#include <functional>

class UIButton : public UIElement {
	REFLECTION_FRIEND;
public:
	UIButton(sf::RenderWindow* window)
	 : UIElement(window), m_state(std::make_unique<UIButtonContext>(this, m_xWindow)) {};
	virtual ~UIButton() {};

	UIButton(const UIButton& other)
		: UIElement(other.m_xWindow),
		m_state(std::make_unique<UIButtonContext>(this, other.m_xWindow)) {}

	virtual UIElement* Clone() const override {
		return new UIButton(*this);
	}

public:
	virtual void Draw(sf::RenderWindow& app, float time = 0) override;
	virtual bool HandleEvent(const sf::Event& e);

public:
    template<typename TState>
    void SetStatesData(StatesData style) {
        static_assert(std::is_base_of_v<IButtonState, TState>);
        m_sStates[std::type_index(typeid(TState))] = std::move(style);
    }

    const StatesData* FindStyle(const IButtonState& state) const {
        auto it = m_sStates.find(std::type_index(typeid(state))); // typeid динамічного типу
        return it != m_sStates.end() ? &it->second : nullptr;
    }

public:
	void Click() {/* if(m_onClick) m_onClick();*/ }
public:
	void SetOnClick(std::function<void()> callback) {
		m_onClick = std::move(callback);
	}

private:
	std::unique_ptr<UIButtonContext> m_state;

private:
	std::function<void()> m_onClick;

    std::unordered_map<std::type_index, StatesData> m_sStates;
};