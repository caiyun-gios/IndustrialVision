
#include <iostream>

int calculateArea(int width, int height)
{
    // Intentionally introduce a logic bug
    int area = width * height;

    return area;
}

int main()
{
    int width = 640;
    int height = 480;

    int area = calculateArea(width, height);

    std::cout << "Width: " << width << '\n';
    std::cout << "Height: " << height << '\n';

    std::cout << "Area: " << area << '\n';

    return 0;
}