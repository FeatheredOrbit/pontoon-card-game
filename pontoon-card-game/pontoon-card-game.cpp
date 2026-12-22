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

struct Hand {
    std::vector<Card> cards;
    bool done = false;
    bool doubled = false;
    bool forfeited = false;
    bool busted = false;
    bool goal = false;

    short bet = 0;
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
static void betting(short& bet);
static short get_hand_value(std::vector<Card>& hand, bool doubled);
static void print_hand(std::vector<Card>& hand, bool banker);

// I hate how cluttered the console gets.
static void clear_console() {
    std::cout << "\x1B[2J\x1B[H" << std::flush;
}

int main()
{
    game_state = GameState::Menu;

    while (game_state != GameState::Exit) {
        switch (game_state) {

        case GameState::Menu:
            clear_console();
            menu();
            break;

        case GameState::Play:
            clear_console();
            new_game();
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

            std::cout << std::endl << "Please input a valid whole number:" << std::endl;

            continue;
        }

        if (bet <= 0) {
            std::cout << std::endl << "Please bet a number bigger than 0" << std::endl;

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

// Calculates the value of the hand given.
static short get_hand_value(std::vector<Card>& hand, bool doubled){
    short value = 0;

    // Keeps track of aces in hand.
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

    // In case of a doubling, all aces that were present are dropped to a value of 1, apart for the double card if it happens to also be an Ace,
    // which can still be of value 11 unless it causes a bust.
    if (doubled) {
        value -= aces * 10;

        // Check if the double card is an Ace, if it is and its full value doesn't cause a bust, keep it full value, otherwise it stays as 1.
        if (hand.back().face == Card::Face::Ace && (value + 10) <= 21) {
            value += 10;
        }
    }

    return value;
}

// Little menu prompt after a game has ended.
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

// Checks for a pontoon.
static void pontoon_check(Hand& hand, std::vector<Card> banker_hand) {
    short player_value = get_hand_value(hand.cards, false);
    short banker_value = get_hand_value(banker_hand, false);

    // If the banker gets a pontoon they win, regardless of if the player got one too or not.
    if (banker_value == 21) {
        print_hand(banker_hand, true);

        std::cout << "Your hand:" << std::endl;
        print_hand(hand.cards, false);

        std::cout << "The banker got a pontoon!" << std::endl << std::endl;

        credits -= hand.bet;
        after_game();
        return;
    }

    // The player wins if only they got a pontoon.
    if (player_value == 21 && banker_value != 21) {
        print_hand(banker_hand, true);

        std::cout << "Your hand:" << std::endl;
        print_hand(hand.cards, false);

        std::cout << "You got a pontoon!" << std::endl << std::endl;

        // Earn double the original bet.
        credits += hand.bet * 2;
        after_game();
        return;
    }
}

// Picks and returns the next card in the deck.
static Card pick_card() {
    Card card = deck[0];

    deck.erase(deck.begin());

    return card;
}

static void game_loop() {
    // 4 hands is the limit in Pontoon (I think).
    Hand hands[4];

    std::vector<Card> banker_hand;

    short active_hands = 1;

    std::cout << std::endl << "You have: "<< credits << " credits. How much do you want to bet?" << std::endl;
    betting(hands[0].bet);

    clear_console();

    // Hands cards to the banker.
    for (int i = 0; i < 2; i++) {
        banker_hand.push_back(pick_card());
    }

    // Hand cards to the player.
    for (int i = 0; i < 2; i++) {
        hands[0].cards.push_back(pick_card());
    }

    // Check if either the player, banker, or both got a pontoon.
    pontoon_check(hands[0], banker_hand);

    // Check if an ace split is possible.
    bool ace_split = hands[0].cards[0].face == Card::Face::Ace && hands[0].cards[1].face == Card::Face::Ace;

    // Splitting logic.
    int current_hand = 0;
    while (current_hand < active_hands) {
        bool can_split = hands[current_hand].cards[0].getValue() == hands[current_hand].cards[1].getValue();

        // Only split if the cards have the same value, 
        // you don't have more than 3 hands active, and the current one is still active.
        if (can_split && active_hands < 4 && !hands[current_hand].done) {
            // Show the current hand.
            std::cout << "Hand " << current_hand + 1 << " got:" << std::endl;
            print_hand(hands[current_hand].cards, false);

            bool split = false;

            std::string choice;

            std::cout << "Do you want to split? [y/n]: ";

            while (true) {

                std::getline(std::cin, choice);

                if (choice == "Y" || choice == "y") {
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

            // If the player split aces, lock the hands.
            if (split && ace_split) {
                hands[current_hand].done = true;
                hands[current_hand + 1].done = true;
            }

            if (split) {
                // The current hand gives one of its cards to the next hand.
                hands[active_hands].cards.push_back(std::move(hands[current_hand].cards[0]));
                hands[current_hand].cards.erase(hands[current_hand].cards.begin());

                // Then both hands pick a new card from the deck.
                hands[active_hands].cards.push_back(pick_card());
                hands[current_hand].cards.push_back(pick_card());

                // Clone the bet over.
                hands[active_hands].bet = hands[current_hand].bet;

                active_hands++;
            }
        }
        else { current_hand++; }
    }

    // For each active deck, do the shenanigans of sticking, twisting, doubling, blablabla bleleble bliblibli.
    while (true) {

        clear_console();

        // Print out hands for the player to review.
        for (int i = 0; i < active_hands; i++) {
            std::cout << "Hand " << i + 1 << " (";

            // Making different text appear based on the status of your hand.

            std::cout << "Bet";

            if (hands[i].doubled) { std::cout << " Doubled"; }

            std::cout << ": " << hands[i].bet << " || ";

            if (hands[i].forfeited) { std::cout << "Forfeited"; }
            else if (hands[i].busted) { std::cout << "Busted"; }
            else if (hands[i].goal) { std::cout << "21"; }
            else { std::cout << "In Play"; }

            std::cout << ")" << std::endl;

            print_hand(hands[i].cards, false);
        }

        // Repeat logic for all hands.
        for (int i = 0; i < active_hands; i++) {

            // Skip if the hand is done playing.
            if (hands[i].done) { continue; }

            std::cout << "Hand " << i + 1 << ": Do you want to:" << std::endl;          

            // Allow twisting unless doubled (otherwise replace it with forfeit).
            if (!hands[i].doubled) {
                std::cout << "(A): Twist" << std::endl;
            }
            else {
                std::cout << "(A): Forfeit" << std::endl;
            }

            bool can_stick = get_hand_value(hands[i].cards, false) >= 15;

            // Add sticking as an option if the hand's value is above 15.
            if (can_stick) {
                std::cout << "(B): Stick" << std::endl;
            }

            // Add doubling if it wasn't done before for this hand.
            if (!hands[i].doubled) {
                std::cout << "(C): Double" << std::endl;
            }

            std::cout << std::endl;

            std::string choice;

            std::cout << "Please input your choice: ";

            while (true) {
                std::getline(std::cin, choice);


                if ((choice == "A" || choice == "a") && !hands[i].doubled) {
                    hands[i].cards.push_back(pick_card());
                    break;
                }
                else if ((choice == "A" || choice == "a") && hands[i].doubled) {
                    hands[i].forfeited = true;
                    hands[i].done = true;
                    break;
                }
                else if ((choice == "B" || choice == "b") && can_stick) {
                    hands[i].done = true;
                    break;
                }
                else if ((choice == "C" || choice == "c") && !hands[i].doubled) {
                    hands[i].bet *= 2;
                    hands[i].doubled = true;
                    break;
                }
                else {
                    std::cout << std::endl << "Please enter a valid input: ";
                }
            }

            std::cout << std::endl;

        }

        


    }
}