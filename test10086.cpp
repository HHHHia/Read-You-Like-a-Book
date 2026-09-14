#include <iostream>

int main()
{
    std::cout << "Hello, World!" << std::endl;

    for (int i = 0; i < 5; ++i)
    {
        std::cout << "Iteration: " << i + 1 << std::endl;
    }

    std::cin.get(); // Wait for user input before closing the console window

    std::cout << "Press Enter to exit..." << std::endl;
    std::cin.get(); // Wait for user input before closing the console window

    return 0;
}
