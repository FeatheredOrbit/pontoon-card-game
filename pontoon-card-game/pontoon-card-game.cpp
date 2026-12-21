#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <string_view>
#include <algorithm>
#include <random>
#include <utility>
#include <limits>
#include <map>

// State to avoid recursion.
enum GameState {
    Menu, 
    Play,
    Exit
} game_state;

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

    short value;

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
    short getValue() {
        return value;
    }
};

std::vector<Card> deck;

// Convenience array to be able to generate the deck more easily.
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

short credits = 1000; 

// In case of a 21, the number of cards used to reach it also matters, this stores the number of cards to the its weight (Bigger weight = better).
const std::map<short, short> hand_weight = {
    {2, 4}, // Pontoon.
    {5, 3}, // 5 card win.
    {3, 2}, // 3 and 4 card win.
    {4, 2}
};

static void menu();
static void new_game();
static void game_loop();
static void after_game();
static void betting(short& bets);
static short get_hand_value(std::vector<Card>& hand);
static void print_hand(std::vector<Card>& hand, bool banker);

int main()
{
    game_state = GameState::Menu;

    while (game_state != GameState::Exit) {
        switch (game_state) {
        case GameState::Menu:
            menu();
            break;
        case GameState::Play:
            new_game();
            break;
        case GameState::Exit:
            break;
        }
    }

    return 0;
}

// The starting menu of the game.
static void menu()
{
    std::string menu_choice;

    std::cout << TextStuff::MenuText;

    while (true) {

        std::getline(std::cin, menu_choice);

        if (menu_choice == "a" || menu_choice == "A") {
            game_state = GameState::Play;
            return;
        }
        else if (menu_choice == "b" || menu_choice == "B") {
        }
        else if (menu_choice == "c" || menu_choice == "C") {
        }
        else if (menu_choice == "d" || menu_choice == "D") {
            game_state = GameState::Exit;
            return;
        }
        else {

            std::cout << TextStuff::InvalidMenuText;

        }

    }

}

// Function that builds and shuffles the deck.
static void new_game() {

    deck.clear();

    Card card = Card(Card::Suits::Clubs, Card::Face::Ace, 0);

    for (Card::Suits suit : suitsList) {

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

    // Shuffle.
    for (int i = std::ssize(deck) - 1; i >= 1; i--) {
        std::uniform_int_distribution<> distrib(0, i);

        int j = distrib(rng);

        std::swap(deck[i], deck[j]);
    }

    game_loop();
}

static void betting(short& bet) {
    while (true) {

        if (!(std::cin >> bet)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Please input a valid whole number:" << std::endl;

            continue;
        }

        if (bet <= 0) {
            std::cout << "Please bet a number bigger than 0" << std::endl;

            continue;
        }

        if (bet > credits) {
            std::cout << "You don't have enough credits (" << credits << ") to bet that much! Try again:" << std::endl;

            continue;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        break;
    }
}

// Calculates the value of the hand given. ["Reminder"] Add a way to check if an Ace had been forced to a 1
static short get_hand_value(std::vector<Card>& hand) {
    short value = 0;

    // Keeps track of aces in the hand.
    short aces = 0;

    for (Card card : hand) {
        value += card.getValue();

        if (card.face == Card::Face::Ace) {
            aces++;
        }
    }

    while (value > 21 && aces > 0) {
        value -= 10;
        aces--;
    }

    return value;
}

static void after_game() {
    std::string choice;

    std::cout << "Game over! Do you want to play again (A), or go back to the main menu (B)? Please input your choice: ";
    
    while (true) {

        std::getline(std::cin, choice);

        if (choice == "a" || choice == "A") {
            return;
        }
        else if (choice == "b" || choice == "B") {
            game_state = GameState::Menu;
            return;
        }
        else {

            std::cout << TextStuff::InvalidMenuText;

        }

    }
    
}

// Prints the hand for the banker or player.
static void print_hand(std::vector<Card>& hand, bool banker) {
    if (banker) {
        std::cout << "The banker's hand: " << std::endl;
    }

    for (Card card : hand) {
        std::cout << "- " << card.getFace() << " of " << card.getSuit() << std::endl;
    }

    std::cout << std::endl;
}

static void game_loop() {
    // Array of decks to allow splitting.
    std::vector<Card> player_hand[4];
    std::vector<Card> banker_hand;

    // In using an array rather than a single short to store bets for cases such as splitting and then doubling, 
    // which would result in 2 or more different bets.
    short bets[4] = {0, 0, 0, 0};

    // Array used to know how many hands are done playing.
    bool hands_went_out[4] = { false, false, false, false };

    short player_value = 0;
    short banker_value = 0;

    short active_decks = 1;
   
    bool can_split = false;
    bool did_split = false;

    std::cout << std::endl << "You have: "<< credits << " credits. How much do you want to bet?" << std::endl;
    betting(bets[0]);
    std::cout << std::endl;

    // Hands cards to the banker.
    for (int i = 0; i < 2; i++) {

        banker_hand.push_back(std::move(deck[0]));
        deck.erase(deck.begin());

    }

    // This loop is used to repeat the first hand logic for all 4 hands in case of splitting, if splitting stops early then the loop is broken out of.
    for (int current_hand = 0; current_hand < 4; current_hand++) {

        // Hand cards to the player.
        for (int i = 0; i < 2; i++) {
            player_hand[current_hand].push_back(std::move(deck[0]));
            deck.erase(deck.begin());
        }

        can_split = player_hand[current_hand][0].getValue() == player_hand[current_hand][1].getValue();

        // Before playing check if either player or banker got a pontoon.
        player_value = get_hand_value(player_hand[current_hand]);
        banker_value = get_hand_value(banker_hand);

        // If the banker gets a pontoon they win, regardless of if the player got one too or not.
        if (banker_value == 21) {
            print_hand(banker_hand, true);
            print_hand(player_hand[current_hand], false);

            std::cout << "The banker got a pontoon!" << std::endl << std::endl;

            credits -= bets[current_hand];
            after_game();
            return;
        }

        // The player wins if only they got a pontoon.
        if (player_value == 21 && banker_value != 21) {
            print_hand(banker_hand, true);
            print_hand(player_hand[current_hand], false);

            std::cout << "You got a pontoon!" << std::endl << std::endl;

            // Earn double the original bet, unless it's a split hand.
            if (!did_split) { bets[current_hand] *= 2; }

            credits += bets[0];
            after_game();
            return;
        }

        // Show the current hand.
        std::cout << "Hand " << current_hand + 1 << ":" << std::endl;
        print_hand(player_hand[current_hand], false);
        std::cout << std::endl;

        if (can_split && current_hand < 3) {
            std::string choice;

            // The reason theres 2 bools to check if the player split is because one is used to prevent doubling the earning if a split hand got a pontoon,
            // so it must stay true once a split happens, while this one is used only here to see which choice was made in the while loop below.
            bool split = false;

            std::cout << "Do you want to split? [y/n]: ";

            while (true) {

                std::getline(std::cin, choice);

                if (choice == "Y" || choice == "y") {
                    did_split = true;
                    split = true;
                    break;
                }
                else if (choice == "N" || choice == "n") {
                    break;
                }
                else {
                    std::cout << "Please input \"y\" for \"yes\" or \"n\" for \"no\": ";
                }

            }

            std::cout << std::endl;

            if (split) { continue; }
           
        }

        break;
    }

    // For each active deck, do the shenanigans of sticking, twisting, doubling, blablabla bleleble bliblibli.
    while (true) {

        for (int i = 0; i < active_decks; i++) {

        }

    }
}