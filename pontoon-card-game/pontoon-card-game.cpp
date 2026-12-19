#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <string_view>
#include <algorithm>
#include <random>
#include <utility>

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

    // Apparently suits aren't important in blackjack, but I guess I'll have them anyway.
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

    uint8_t value;

    Card(Suits s, Face f, uint8_t v) : suit(s), face(f), value(v) {}

    // Member function that returns a string to print out based on the enum value of the suit.
    std::string getSuit() {
        switch (suit) {
        case Spades:
            return "Spades";

        case Hearts:
            return "Hearts";

        case Diamonds:
            return "Diamonds";

        case Clubs:
            return "Clubs";
        }
    }

    // Member function that returns a string to print out based on the enum value of the face.
    std::string getFace() {
        switch (face) {
        case NumberedCard:
            // In case of a numbered card we print the number rather than the name of the face.
            return std::to_string(getValue());

        case Ace:
            return "Ace";

        case Jack:
            return "Jack";

        case Queen:
            return "Queen";

        case King:
            return "King";
        }
    }

    // Member function used to cast the value to an integer and return it.
    int getValue() {
        return static_cast<int>(value);
    }
};

// Make deck global so I don't have to pass it around functions like ping pong.
std::vector<Card> deck;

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
static void game_loop();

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

    // Clear any existing cards from previous games.
    deck.clear();

    // Initialize a card variable with random data so that the compiler doesn't complain about redeclarations inside the switch statement.
    Card card = Card(Card::Suits::Clubs, Card::Face::Ace, 0);

    // Iterate over all existing suits.
    for (Card::Suits suit : suitsList) {

        // Iterate over all existing faces.
        for (Card::Face face : cardFaceList) {

            switch (face) {
                // In case of a numbered card we need to insert one per possible value (2 - 10).
            case Card::Face::NumberedCard:
                for (int i = 2; i < 11; i++) {
                    card = Card(suit, face, i);
                    deck.push_back(card);
                }

                break;

                // Otherwise we add it straight up.
            case Card::Face::Jack:
            case Card::Face::King:
            case Card::Face::Queen:
                card = Card(suit, face, 10);
                deck.push_back(card);
                break;

                // In case of ACEs we default to 11, the value will be changed to 1 during the gameloop if it causes a bust.
            case Card::Face::Ace:
                card = Card(suit, face, 11);
                deck.push_back(card);
                break;
            }

        }

    }

    std::random_device rd;
    std::mt19937 rng(rd());

    // Shuffle the deck.
    for (int i = std::ssize(deck) - 1; i >= 1; i--) {
        std::uniform_int_distribution<> distrib(0, i);

        int j = distrib(rng);

        std::swap(deck[i], deck[j]);
    }

    game_loop();

}

static void game_loop() {
    // Vectors to store the deck of both the player and the banker. The player uses an array of vectors to store additional decks in case of a split. The max is 4 apparently.
    std::vector<Card> player_deck[4];
    std::vector<Card> banker_deck;

    // Also log how much the banker and the player have at the moment.
    short player_value = 0;
    short banker_value = 0;
   
    bool can_split = false;

    std::cout << std::endl << "You got:" << std::endl;

    // Code for giving out the initial hand.

    // Hand 2 cards to the player.
    for (int i = 0; i < 2; i++) {

        std::cout << "  - " << deck[0].getFace() << " of " << deck[0].getSuit() << std::endl;

        // Move a card from the deck to the player's hand. (Apparently std::move is better for moving items between vectors because it relocates the pointer to the item rather than allocating new memory and then copying, thanks Google).
        player_deck[0].push_back(std::move(deck[0]));
        deck.erase(deck.begin());

    }

    // Check if the player can split by checking if the 2 dealt cards are equal in value.
    if (player_deck[0][0].getValue() == player_deck[0][1].getValue()) { can_split = true; }

    // Repeat for the banker.
    for (int i = 0; i < 2; i++) {

        banker_deck.push_back(std::move(deck[0]));
        deck.erase(deck.begin());

    }

    // Stick, twist and double, and maybe split.
    while (true) {



    }
}