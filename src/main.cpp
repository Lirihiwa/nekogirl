#include <iostream>
#include <SFML/Graphics.hpp>
#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <ctime>

#include "widgets/Button.h"

std::string get_random_image_url() {
    const cpr::Response res = cpr::Get(cpr::Url{"https://api.nekosia.cat/api/v1/images/ribbon"});

    nlohmann::json json = nlohmann::json::parse(res.text);

    return json["image"]["original"]["url"];
}

void update_image(sf::Texture &texture) {
    if (const cpr::Response r = cpr::Get(cpr::Url{get_random_image_url()}); r.status_code == 200) {
        texture.loadFromMemory(r.text.data(), r.text.size());
    } else {
        std::cerr << "Error: " << r.status_code << std::endl;
    }
}

void update_sprite(sf::Sprite &sprite, const sf::Texture &texture, const sf::RenderWindow &window) {
    sprite.setTexture(texture, true);

    const float textureHeight = static_cast<float>(texture.getSize().y);
    constexpr float maxHeight = 500.f;
    const float scale = maxHeight / textureHeight;

    sprite.setOrigin(sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);
    sprite.setPosition(static_cast<float>(window.getSize().x) / 2, static_cast<float>(window.getSize().y) / 2 - 50);
    sprite.setScale(scale, scale);
}

void save_texture_to_disk(const sf::Texture& texture) {
    if (texture.getSize().x == 0) {
        std::cerr << "Nothing to save!" << std::endl;
        return;
    }

    if (const std::string folderName = "downloads"; !std::filesystem::exists(folderName)) {
        std::filesystem::create_directory(folderName);
    }

    const std::time_t t = std::time(nullptr);
    const std::tm* now = std::localtime(&t);

    char filename[100];
    std::strftime(filename, sizeof(filename), "downloads/img_%Y-%m-%d_%H-%M-%S.png", now);

    if (const sf::Image img = texture.copyToImage(); img.saveToFile(filename)) {
        std::cout << "Saved to: " << filename << std::endl;
    } else {
        std::cerr << "Failed to save file!" << std::endl;
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(1000, 600), "Nekogirl", sf::Style::None);
    window.setFramerateLimit(60);

    sf::Texture texture;
    sf::Sprite sprite;

    sf::Font font;
    font.loadFromFile("../src/fonts/ArialRegular.ttf");

    texture.setSmooth(true);
    update_image(texture);
    update_sprite(sprite, texture, window);

    auto btn = Button(0, 525, "Next", font, [&texture, &sprite, &window] {
        update_image(texture);
        update_sprite(sprite, texture, window);
    });

    auto btnSave = Button(924, 525, "Save", font, [&texture] {
        save_texture_to_disk(texture);
    });


    sf::Event event{};
    while (window.isOpen()) {
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();

            if (event.type == sf::Event::KeyPressed) {
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }

                if (event.key.code == sf::Keyboard::Enter) {
                    update_image(texture);
                    update_sprite(sprite, texture, window);
                }
            }

            btn.handle_event(event, window);
            btnSave.handle_event(event, window);
        }

        window.clear(sf::Color(70, 70, 70, 255));
        window.draw(sprite);
        btn.draw(window);
        btnSave.draw(window);
        window.display();
    }

    return 0;
}