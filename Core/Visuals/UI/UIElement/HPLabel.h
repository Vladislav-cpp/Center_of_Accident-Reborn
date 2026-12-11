#pragma once
#include "WorldView.h"

class HPLabel : public IWorldView {
    public:
    HPLabel(sf::Vector2f objSize);

    HPLabel* Clone() const override {
        return new HPLabel(*this);
    }

    virtual void UpdateProperties() override;

    // малювання хп бару
    void Draw(sf::RenderWindow& app, float time = 0) override;

    private:
    void SetHP(int hp);
    virtual void SetCoord(sf::Vector2f position) override;

    protected:
    sf::RectangleShape m_BackgroundBar; // чорна/сіра підложка
    sf::RectangleShape m_ForegroundBar; // зелений бар HP
    
    sf::Vector2f m_ObjectSize{};
    float m_HPPercent = 1.f;
    int m_iMaxHp = 0;
};
