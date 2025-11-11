/*
------------------------------------------------------------------------------
Includes
------------------------------------------------------------------------------
*/
#include "SFML/Graphics.hpp"

#include <iostream>
#include <sstream>
#include <string_view>
/*
------------------------------------------------------------------------------
Configurable parameters
------------------------------------------------------------------------------
*/
std::string_view constexpr FILE_PATH = "example.png";
/*
------------------------------------------------------------------------------
Main
------------------------------------------------------------------------------
*/
int main() {

    // Create the window
    sf::RenderWindow window(
        sf::VideoMode::getFullscreenModes()[3],
        "Pixel Perfect Tool",
        sf::State::Windowed
        );

    // Load the sprite sheet texture
    sf::Texture sheet;
    if (!sheet.loadFromFile(FILE_PATH)) {

        std::cout << "Failed to load texture" << std::endl;
        return -1;
    }

    sf::Vector2u const texture_size = sheet.getSize();
    std::cout        <<
    "Texture size: " <<
    texture_size.x   <<
    "x"              <<
    texture_size.y   <<
    " pixels"        <<
    std::endl;

    // Create sprites
    sf::Sprite full_sprite(sheet);
    sf::Sprite test_sprite(sheet);

    // Manual positioning
    int start_x      = 0;
    int start_y      = 0;
    int frame_width  = 16;
    int frame_height = 16;

    // Position sprites
    full_sprite.setPosition({  10.f, 100.f });
    test_sprite.setPosition({ 600.f, 200.f });
    test_sprite.setScale   ({  2.0f,  2.0f });

    // Scale full sprite to fit
    float const full_scale = std::min(
        1500.0f / texture_size.x,
        1500.0f / texture_size.y
        );
    full_sprite.setScale({ full_scale, full_scale });

    // Highlight rectangle for current frame
    sf::RectangleShape highlight;
    highlight.setFillColor       (sf::Color::Transparent);
    highlight.setOutlineColor    (sf::Color::Red        );
    highlight.setOutlineThickness(2.0f                  );

    // Set initial frame
    test_sprite.setTextureRect(sf::IntRect(
        {     start_x,      start_y },
        { frame_width, frame_height }
        ));

    std::cout << "\n=== PIXEL PERFECT TOOL CONTROLS ==="                   << std::endl;
    std::cout << "Arrow Keys : Move selection by 1 pixel"                  << std::endl;
    std::cout << "WASD       : Move selection by 4 pixels (faster)"        << std::endl;
    std::cout << "Q/E        : Adjust frame width by 1 pixel"              << std::endl;
    std::cout << "Z/C        : Adjust frame height by 1 pixel"             << std::endl;
    std::cout << "Shift + Q/E: Adjust frame width by 4 pixels"             << std::endl;
    std::cout << "Shift + Z/C: Adjust frame height by 4 pixels"            << std::endl;
    std::cout << "R          : Reset to 0,0 with 16x16 size"               << std::endl;
    std::cout << "P          : Print current perfect coordinates for code" << std::endl;
    std::cout << "ESC        : Exit"                                       << std::endl;

    auto print_coords = [&]() {
        std::cout << "\n=== CURRENT COORDINATES ==="                                       << std::endl;
        std::cout << "Position: "                << start_x      << ", " << start_y        << std::endl;
        std::cout << "Size: "                    << frame_width  << 'x'  << frame_height   << std::endl;
        std::cout << "\nFor your code use:"                                                << std::endl;
        std::cout << "const int frameWidth = "   << frame_width  << ';'                    << std::endl;
        std::cout << "const int frameHeight = "  << frame_height << ';'                    << std::endl;
        std::cout << "// First frame at pixel (" << start_x      << ", " << start_y << ')' << std::endl;
        std::cout << "sprite.setTextureRect(sf::IntRect({" << start_x << ", " << start_y << "}, {" << frame_width << ", " << frame_height << "}));" << std::endl;
        std::cout << "  ==========================="                                       << std::endl;
    };

    print_coords();

    // Main loop
    while (window.isOpen()) {

        bool shift_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
                             sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);

        // Handle events
        while (std::optional const event = window.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {

                window.close();
            }

            if (auto key = event->getIf<sf::Event::KeyPressed>()) {

                bool updateFrame = false;

                switch (key->code) {

                case sf::Keyboard::Key::Escape: {
                    window.close();
                    break;
                }

                case sf::Keyboard::Key::Left: {

                    start_x     = std::max(0, start_x - 1);
                    updateFrame = true;
                    break;
                }

                case sf::Keyboard::Key::Right: {

                    start_x     = std::min(static_cast<int>(texture_size.x) - frame_width, start_x + 1);
                    updateFrame = true;
                    break;
                }

                case sf::Keyboard::Key::Up: {

                    start_y     = std::max(0, start_y - 1);
                    updateFrame = true;
                    break;
                }
                case sf::Keyboard::Key::Down: {

                    start_y     = std::min(static_cast<int>(texture_size.y) - frame_height, start_y + 1);
                    updateFrame = true;
                    break;
                }
                case sf::Keyboard::Key::A: {

                    start_x     = std::max(0, start_x - 4);
                    updateFrame = true;
                    break;
                }
                case sf::Keyboard::Key::D: {

                    start_x     = std::min(static_cast<int>(texture_size.x) - frame_height, start_x + 4);
                    updateFrame = true;
                    break;
                }
                case sf::Keyboard::Key::W: {

                    start_y     = std::max(0, start_y - 4);
                    updateFrame = true;
                    break;
                }
                case sf::Keyboard::Key::S: {

                    start_y     = std::min(static_cast<int>(texture_size.y) - frame_height, start_y + 4);
                    updateFrame = true;
                    break;
                }
                case sf::Keyboard::Key::Q: {

                    int const step = shift_pressed ? 4 : 1;
                    frame_width    = std::max(1, frame_width - step);
                    updateFrame    = true;
                    break;
                }
                case sf::Keyboard::Key::E: {

                    int const step = shift_pressed ? 4 : 1;
                    frame_width    = std::min(static_cast<int>(texture_size.x) - start_x, frame_width + step);
                    updateFrame    = true;
                    break;
                }
                case sf::Keyboard::Key::Z: {

                    int const step = shift_pressed ? 4 : 1;
                    frame_height   = std::max(1, frame_height - step);
                    updateFrame    = true;
                    break;
                }
                case sf::Keyboard::Key::C: {

                    int const step = shift_pressed ? 4 : 1;
                    frame_height   = std::min(static_cast<int>(texture_size.y) - start_y, frame_height + step);
                    updateFrame    = true;
                    break;
                }
                case sf::Keyboard::Key::R: {

                    start_x      = 0;
                    start_y      = 0;
                    frame_width  = 16;
                    frame_height = 16;
                    updateFrame  = true;
                    break;
                }
                case sf::Keyboard::Key::P: {

                    print_coords();
                    break;
                }
                }

                if (updateFrame) {

                    test_sprite.setTextureRect(sf::IntRect(
                        {     start_x,      start_y },
                        { frame_width, frame_height }
                        ));
                    std::cout    <<
                    "Position: " <<
                    start_x      <<
                    ","          <<
                    start_y      <<
                    " Size: "    <<
                    frame_width  <<
                    "x"          <<
                    frame_height <<
                    std::endl;
                }
            }
        }

        // Update highlight rectangle on full sprite
        highlight.setPosition({
            10.f  + (start_x * full_scale),
            100.f + (start_y * full_scale)
            });
        highlight.setSize({
            frame_width  * full_scale,
            frame_height * full_scale
            });

        // Clear and render
        window.clear(sf::Color(50, 50, 100));

        // Draw full sprite sheet with highlight
        window.draw(full_sprite);
        window.draw(highlight  );

        // Draw current frame (enlarged)
        window.draw(test_sprite);

        window.display();
    }

    return 0;
}