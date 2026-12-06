#include <SFML/Graphics.hpp>
#include "ComplexPlane.h"
#include <iostream>

int main()
{
    // Initialize window
    int width = sf::VideoMode::getDesktopMode().width / 2;
    int height = sf::VideoMode::getDesktopMode().height / 2;

    sf::RenderWindow window(
        sf::VideoMode(width, height),
        "Mandelbrot Set",
        sf::Style::Titlebar | sf::Style::Close
    );

    window.setFramerateLimit(60);

    // Initialize complex plane
    ComplexPlane complexPlane(width, height);

    // Initialize font
    sf::Font font;

    if (!font.loadFromFile("Arimo-Regular.ttf"))
    {
        std::cout << "Failed to load font\n";
        return 1;
    }

    // Initialize text
    sf::Text text;

    text.setFont(font);
    text.setCharacterSize(18);
    text.setFillColor(sf::Color::White);
    text.setPosition(10.f, 10.f);
    text.setOutlineColor(sf::Color::Black);
    text.setOutlineThickness(1.f);

    // Main loop
    while (window.isOpen())
    {
        // HANDLE INPUT

        sf::Event event;

        while (window.pollEvent(event))
        {
            if (event.type == sf::Event::Closed)
            {
                window.close();
            }

            if (event.type == sf::Event::MouseButtonPressed)
            {
                if (event.mouseButton.button == sf::Mouse::Left)
                {
                    complexPlane.setCenter({
                        event.mouseButton.x,
                        event.mouseButton.y
                        });

                    complexPlane.zoomIn();
                }
                else if (event.mouseButton.button == sf::Mouse::Right)
                {
                    complexPlane.setCenter({
                        event.mouseButton.x,
                        event.mouseButton.y
                        });

                    complexPlane.zoomOut();
                }

                complexPlane.setMouseLocation({
                    event.mouseButton.x,
                    event.mouseButton.y
                    });
            }

            if (event.type == sf::Event::MouseMoved)
            {
                complexPlane.setMouseLocation({
                    event.mouseMove.x,
                    event.mouseMove.y
                    });
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
        {
            window.close();
        }

        if (!window.isOpen())
            break;

        // UPDATE SCENE

        complexPlane.updateRender();
        complexPlane.loadText(text);

        // DRAW SCENE

        window.clear();
        window.draw(complexPlane);
        window.draw(text);
        window.display();
    }

    return 0;
}