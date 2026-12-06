#include "ComplexPlane.h"
#include <cmath>
#include <sstream>

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight)
{
    m_pixel_size = { pixelWidth, pixelHeight };

    m_aspectRatio = static_cast<float>(pixelHeight)
        / pixelWidth;

    m_plane_center = { 0, 0 };

    m_plane_size = {
        BASE_WIDTH,
        BASE_HEIGHT * m_aspectRatio
    };

    m_mouseLocation = { 0, 0 };

    m_zoomCount = 0;

    m_State = State::CALCULATING;

    m_vArray.setPrimitiveType(sf::Points);

    m_vArray.resize(pixelWidth * pixelHeight);
}

void ComplexPlane::draw(sf::RenderTarget& target,
    sf::RenderStates states) const
{
    target.draw(m_vArray, states);
}

void ComplexPlane::updateRender()
{
    if (m_State == State::CALCULATING)
    {
        for (int i = 0; i < m_pixel_size.y; i++)
        {
            for (int j = 0; j < m_pixel_size.x; j++)
            {
                int index = j + i * m_pixel_size.x;

                m_vArray[index].position = {
                    static_cast<float>(j),
                    static_cast<float>(i)
                };

                sf::Vector2f coord =
                    mapPixelToCoords({ j, i });

                std::size_t count = countIterations(coord);

                sf::Uint8 r, g, b;

                iterationsToRGB(count, r, g, b);

                m_vArray[index].color =
                    sf::Color(r, g, b);
            }
        }

        m_State = State::DISPLAYING;
    }
}

void ComplexPlane::zoomIn()
{
    m_zoomCount++;

    float x = BASE_WIDTH *
        std::pow(BASE_ZOOM, m_zoomCount);

    float y = BASE_HEIGHT * m_aspectRatio *
        std::pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = { x, y };

    m_State = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
    m_zoomCount--;

    float x = BASE_WIDTH *
        std::pow(BASE_ZOOM, m_zoomCount);

    float y = BASE_HEIGHT * m_aspectRatio *
        std::pow(BASE_ZOOM, m_zoomCount);

    m_plane_size = { x, y };

    m_State = State::CALCULATING;
}

void ComplexPlane::setCenter(sf::Vector2i mousePixel)
{
    m_plane_center = mapPixelToCoords(mousePixel);

    m_State = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(sf::Vector2i mousePixel)
{
    m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(sf::Text& text)
{
    std::stringstream ss;

    ss << "Mandelbrot Set";

    ss << "\nCenter: (" << m_plane_center.x
        << ", " << m_plane_center.y << ")";

    ss << "\nCursor: (" << m_mouseLocation.x
        << ", " << m_mouseLocation.y << ")";

    ss << "\nLeft-click to zoom in";
    ss << "\nRight-click to zoom out";

    text.setString(ss.str());
}

std::size_t ComplexPlane::countIterations(sf::Vector2f coord)
{
    std::complex<double> c(coord.x, coord.y);
    std::complex<double> z(0, 0);

    std::size_t count = 0;

    while (std::norm(z) <= 4.0 && count < MAX_ITER)
    {
        z = z * z + c;
        count++;
    }

    return count;
}

void ComplexPlane::iterationsToRGB(std::size_t count,
    sf::Uint8& r,
    sf::Uint8& g,
    sf::Uint8& b)
{
    if (count == MAX_ITER)
    {
        r = g = b = 0;
    }
    else
    {
        r = static_cast<sf::Uint8>(count * 255 / MAX_ITER);
        g = r;
        b = r;
    }
}

sf::Vector2f ComplexPlane::mapPixelToCoords(sf::Vector2i mousePixel)
{
    float x = static_cast<float>(mousePixel.x)
        / m_pixel_size.x;

    float y = static_cast<float>(mousePixel.y)
        / m_pixel_size.y;

    x = x * m_plane_size.x;
    y = y * m_plane_size.y;

    x = x + m_plane_center.x - m_plane_size.x / 2.0f;

    y = m_plane_center.y + m_plane_size.y / 2.0f - y;

    return { x, y };
}