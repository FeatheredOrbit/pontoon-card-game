#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <string_view>

// Namespace to store text to easily find everything.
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

enum Suits {
    Spades,
    Hearts,
    Diamonds,
    Clubs
};

// Convenience array to be able to iterate over the suits and generate the deck with less code.
constexpr std::array<Suits, 4> suitsList = { Suits::Spades, Suits::Hearts, Suits::Diamonds, Suits::Clubs };

struct CardType {

    enum Face {
        Ace, // 1 or 11
        NumberedCard, // 2 to 10
        Jack, // 10
        Queen, // 10
        King, // 10

    } face;

    // Only needed for 'Face::NumberedCard'. Kind of a waste of memory but yeah.
    int value;
};

// Convenience array to be able to iterate over the faces and generate the deck with less code.
constexpr std::array<CardType::Face, 5> cardFaceList = { CardType::Face::Ace, CardType::Face::NumberedCard, CardType::Face::Jack, CardType::Face::Queen, CardType::Face::Queen };

struct Card {
    Suits suit;
    CardType card_type;
};

// Function declarations.
static void menu();
static void new_game();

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

        std::getline(std::cin, menu_choice);

        // I could technically make the string uppercase and that way have to only compare to the upper case letters rather than 
        // both upper and lower case, but oh god, just look up how to make a string upper case, I think it's easier to read 
        // doing it like this.
        if (menu_choice == "a" || menu_choice == "A") {
            new_game();
            return;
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

static void new_game() {

    std::vector<Card> deck;

    // Iterate over all existing suits.
    for (Suits suit : suitsList) {

        // Iterate over all existing faces.
        for (CardType::Face face : cardFaceList) {

            // In case of a numbered card we need to input one per value (2 - 10).
            if (face == CardType::Face::NumberedCard) {

                for (int i = 2; i < 11; i++) {

                }

            }


        }

    }

}