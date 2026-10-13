#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <string_view>
#include <algorithm>
#include <random>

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

struct Card {

    enum Suits {
        Spades,
        Hearts,
        Diamonds,
        Clubs
    } suit;

    enum Face {
        NumberedCard, // 2 to 10.
        Ace, // 1 or 11.
        Jack, // 10.
        Queen, // 10.
        King, // 10.

    } face;

    // Only needed for 'Card::Face::NumberedCard'. Kind of a waste of memory but I reduce it by using an 8 bit integer.
    uint8_t value;

    Card(Suits s, Face f, uint8_t v) : suit(s), face(f), value(v) {}

    int getValue() {
        return static_cast<int>(value);
    }
};

// Convenience array to be able to generate the deck with less code.
constexpr std::array<Card::Suits, 4> suitsList = { 
    Card::Suits::Spades, 
    Card::Suits::Hearts, 
    Card::Suits::Diamonds,
    Card::Suits::Clubs 
};
constexpr std::array<Card::Face, 5> cardFaceList = { 
    Card::Face::NumberedCard, 
    Card::Face::Ace,
    Card::Face::Jack, 
    Card::Face::Queen, 
    Card::Face::King 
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

// Function that creates a deck of cards and shuffles it.
static void new_game() {

    std::vector<Card> deck;

    // Iterate over all existing suits.
    for (Card::Suits suit : suitsList) {

        // Iterate over all existing faces.
        for (Card::Face face : cardFaceList) {

            // In case of a numbered card we need to insert one per possible value (2 - 10).
            if (face == Card::Face::NumberedCard) {

                for (int i = 2; i < 11; i++) {
                    Card card = Card(suit, face, i);
                    deck.push_back(card);
                }

                continue;
            }

            // Otherwise we add it straight up.
            // I insert 0 as the value since I don't need it for non numbered cards.
            Card card = Card(suit, face, 0);
            deck.push_back(card);


        }

    }

    // Now shuffle the deck.
    auto rng = std::default_random_engine{};
    std::ranges::shuffle(deck, rng);

}