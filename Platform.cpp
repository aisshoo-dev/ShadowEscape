#include "Platform.h"
#include <cmath>

Platform::Platform(float x, float y, float w, float h, PlatformType type)
    : x(x), y(y), w(w), h(h), type(type)
{}

sf::FloatRect Platform::getBounds() const {
    return sf::FloatRect({ x, y }, { w, h });
}

void Platform::draw(sf::RenderWindow& window, float gameTime) const {
    if (type == PlatformType::Solid) {
        if (h >= 80.f) {
            
            sf::RectangleShape ground({ w, h });
            ground.setPosition({ x, y });
            ground.setFillColor(sf::Color(22, 22, 22));
            window.draw(ground);

            sf::RectangleShape edge({ w, 3.f });
            edge.setPosition({ x, y });
            edge.setFillColor(sf::Color::White);
            window.draw(edge);

            
            for (float gx = 40.f; gx < w; gx += 40.f) {
                sf::RectangleShape line({ 1.f, h - 3.f });
                line.setPosition({ x + gx, y + 3.f });
                line.setFillColor(sf::Color(38, 38, 38));
                window.draw(line);
            }
        } else {
            
            sf::RectangleShape plat({ w, h });
            plat.setPosition({ x, y });
            plat.setFillColor(sf::Color::White);
            window.draw(plat);

            
            for (float nx = 8.f; nx < w - 6.f; nx += 16.f) {
                sf::RectangleShape notch({ 6.f, 6.f });
                notch.setPosition({ x + nx, y + 4.f });
                notch.setFillColor(sf::Color(180, 180, 180));
                window.draw(notch);
            }

            sf::RectangleShape shadow({ w, 3.f });
            shadow.setPosition({ x, y + h });
            shadow.setFillColor(sf::Color(80, 80, 80));
            window.draw(shadow);
        }
    } else {
        
        float pulse = 0.6f + 0.4f * std::sin(gameTime * 4.f + x * 0.05f);
        auto alpha = static_cast<std::uint8_t>(255.f * pulse);
        sf::Color barrierColor(255, 255, 255, alpha);

        float dashLen  = 12.f;
        float gapLen   = 8.f;
        float offset   = std::fmod(gameTime * 30.f, dashLen + gapLen);
        float current  = -offset;

        while (current < h) {
            float ds = std::max(0.f, current);
            float de = std::min(h, current + dashLen);
            if (de > ds) {
                sf::RectangleShape dash({ w, de - ds });
                dash.setPosition({ x, y + ds });
                dash.setFillColor(barrierColor);
                window.draw(dash);
            }
            current += dashLen + gapLen;
        }

        
        sf::RectangleShape leftEdge({ 2.f, h });
        leftEdge.setPosition({ x - 2.f, y });
        leftEdge.setFillColor(sf::Color(255, 255, 255, alpha / 2));
        window.draw(leftEdge);

        sf::RectangleShape rightEdge({ 2.f, h });
        rightEdge.setPosition({ x + w, y });
        rightEdge.setFillColor(sf::Color(255, 255, 255, alpha / 2));
        window.draw(rightEdge);
    }
}
