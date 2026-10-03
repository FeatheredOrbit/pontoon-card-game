#include <iostream>
#include <string_view>

namespace TextStuff {
    constexpr std::string_view MenuText = R"(
    Welcome to Pontoon or however you spell it!

    A: New Game
    B: Help
    C: About
    D: Exit Game

    Please input your choice: )";

    constexpr std::string_view InvalidMenuText = R"(
    Provided input is invalid.
    Please input your choice: )";
}

// Function declarations.
static void menu();

int main()
{
    menu();

    return 0;
}

static void menu() 
{
    // Choice made by the user in the menu.
    std::string menu_choice;

    std::cout << TextStuff::MenuText;

    // Loop until a valid option is given.
    while (true) {

        std::cin >> menu_choice;

        // I could technically make the string uppercase and that way have to only compare to the upper case letters rather than 
        // both upper and lower case, but oh god, just look up how to make a string upper case, I think it's easier to read 
        // doing it like this.
        if (menu_choice == "a" || menu_choice == "A") {
            std::cout << "New Game"; // Todo
        }
        else if (menu_choice == "b" || menu_choice == "B") {
            std::cout << "Help"; // Todo
        }
        else if (menu_choice == "c" || menu_choice == "C") {
            std::cout << "About"; // Todo
        }
        else if (menu_choice == "d" || menu_choice == "D") {
            return;
        }
        else {
            
            std::cout << TextStuff::InvalidMenuText;

        }

    }

}