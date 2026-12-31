
#include <iostream>

int main()
{
    int* data = new int[3];

    data[0] = 100;
    data[1] = 200;
    data[2] = 300;

    std::cout << "Data allocated\n";

    delete[] data;

    std::cout << "Data released\n";

    // Intentional Use After Free
    volatile int value = data[0];

    std::cout << value << '\n';

    return 0;
}