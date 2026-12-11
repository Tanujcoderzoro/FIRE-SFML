#include <SFML/Graphics.hpp>
#include <vector>
#include <cstdlib>
#include <cmath>

struct FireParticle {
    sf::CircleShape shape;
    sf::Vector2f velocity;
    float life = 1.f;
    float maxLife = 1.f;
    float startSize = 10;
};

int main() {
    sf::RenderWindow window(sf::VideoMode({800, 600}), "Fire");
    window.setFramerateLimit(60);
    srand((unsigned)time(0));

    std::vector<FireParticle> fire;

    // Fire position - start at bottom center
    sf::Vector2f firePos = {400, 500};

    // Wood logs for campfire look
    sf::RectangleShape log1({80, 15});
    log1.setFillColor(sf::Color(100, 50, 0));
    log1.setPosition({360, 500});
    log1.setRotation(sf::degrees(20));

    sf::RectangleShape log2({80, 15});
    log2.setFillColor(sf::Color(80, 40, 0));
    log2.setPosition({360, 500});
    log2.setRotation(sf::degrees(-20));

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Move fire with mouse
            if (auto* mouse = event->getIf<sf::Event::MouseMoved>()) {
                firePos = {(float)mouse->position.x, (float)mouse->position.y};
            }
        }

        // ===== SPAWN FIRE - 8 particles per frame =====
        for (int i = 0; i < 8; i++) {
            FireParticle p;
            // Start near center, small random offset
            float offsetX = (rand() % 30 - 15); // -15 to +15
            p.shape.setPosition({firePos.x + offsetX, firePos.y});

            p.startSize = 6 + rand() % 8; // 6-14 size
            p.shape.setRadius(p.startSize);
            p.shape.setOrigin({p.startSize, p.startSize});

            // Velocity: UP + slight sideways wiggle
            float vx = (rand() % 60 - 30); // -30 to +30 sideways
            float vy = -(100 + rand() % 150); // -100 to -250 UP (negative = up)
            p.velocity = {vx, vy};

            p.maxLife = 0.4f + (rand() % 60) / 100.f; // 0.4 - 1.0 sec
            p.life = p.maxLife;
            fire.push_back(p);
        }

        // ===== UPDATE FIRE =====
        for (int i = (int)fire.size() - 1; i >= 0; i--) {
            FireParticle& p = fire[i];
            p.life -= dt;
            if (p.life <= 0) {
                fire.erase(fire.begin() + i);
                continue;
            }

            // Fire goes UP, and slows down as it rises
            p.velocity.y -= 100 * dt; // accelerates up
            p.velocity.x += (rand() % 20 - 10) * dt; // flicker wiggle

            p.shape.move(p.velocity * dt);

            // Life 1 -> 0
            float t = p.life / p.maxLife; // 1 = just born, 0 = dead

            // SHRINK as it dies
            float newSize = p.startSize * t;
            p.shape.setRadius(newSize);
            p.shape.setOrigin({newSize, newSize});

            // COLOR: Yellow (born) -> Orange (middle) -> Dark Red (dying)
            sf::Color col;
            if (t > 0.6f) {
                // Yellow to Orange
                col = sf::Color(255, (std::uint8_t)(200 * t + 50), 0);
            } else if (t > 0.3f) {
                // Orange to Red
                col = sf::Color(255, (std::uint8_t)(150 * t), 0);
            } else {
                // Red to Dark / Fade
                col = sf::Color((std::uint8_t)(180 * t + 50), 0, 0);
            }
            col.a = (std::uint8_t)(255 * t); // fade out
            p.shape.setFillColor(col);
        }

        window.clear(sf::Color(10, 10, 20));
        // Draw logs only if fire is at campfire position - skip for mouse mode
        for (auto& p : fire) window.draw(p.shape);
        window.display();
    }
    return 0;
}