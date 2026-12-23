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

// Namespace to store text that is used often, or just text that takes up a lot of space.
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

enum GameState {
    Menu,
    Play,
    Exit
} game_state;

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
    bool pontoon = false;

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

// For betting.
short credits = 500; 

static void menu();
static void new_game();
static void game_loop();
static void after_game();
static void betting(short& bet);
static short get_hand_value(Hand& hand);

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

// Function that handles betting.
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
static short get_hand_value(Hand& hand){
    short value = 0;

    // Keeps track of aces in hand.
    short aces = 0;

    for (Card card : hand.cards) {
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
    if (hand.doubled) {
        value -= aces * 10;

        // Check if the double card is an Ace, if it is and its full value doesn't cause a bust, keep it full value, otherwise it stays as 1.
        if (hand.cards.back().face == Card::Face::Ace && (value + 10) <= 21) {
            value += 10;
        }
    }

    return value;
}

// Little menu prompt after a game has ended.
static void after_game() {
    std::string choice;

    std::cout << "Game over!";

    if (credits <= 0) {
        std::cout << " You ran out of credits, please reset the game to refill them.";

        std::exit(0);
    }

    std::cout << " Do you want to play again(A), or go back to the main menu(B) ? Please input your choice : ";
    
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

            std::cout << "Provided input is invalid. Please input your choice: ";

        }

    }
    
}

// Prints the hand for the banker or player.
static void print_hand(Hand& hand, int hand_number, bool banker) {
    if (banker) {
        std::cout << "The banker's hand: " << std::endl;
    }
    else {
        std::cout << "Hand " << hand_number + 1 << " (";

        // Making different text appear based on the status of your hand.

        std::cout << "Bet";

        if (hand.doubled) { std::cout << " Doubled"; }

        std::cout << ": " << hand.bet << " || ";

        if (hand.forfeited) { std::cout << "Forfeited"; }
        else if (hand.busted) { std::cout << "Busted"; }
        else if (hand.done) { std::cout << "Done Playing"; }
        else if (hand.goal) { std::cout << "21"; }
        else if (hand.pontoon) { std::cout << "Pontoon"; }
        else { std::cout << "In Play"; }

        std::cout << ")" << std::endl;
    }

    for (Card card : hand.cards) {
        std::cout << "- " << card.getFace() << " of " << card.getSuit() << std::endl;
    }

    std::cout << std::endl;
}

// Gives or takes credits and prints the win/loss.
static void hand_payout(int bet) {
    if (bet < 0) {
        std::cout << "You lost ";
    }
    else {
        std::cout << "You won ";;
    }

    std::cout << std::abs(bet) << " credits.";

    std::cout << std::endl;

    credits += bet;
}

// Checks for a pontoon.
static void pontoon_check(Hand& hand, Hand& banker_hand) {
    short player_value = get_hand_value(hand);
    short banker_value = get_hand_value(banker_hand);

    // If the banker gets a pontoon they win, regardless of if the player got one too or not. And you also lose double your bet.
    if (banker_value == 21) {
        print_hand(banker_hand, 0, true);

        std::cout << "Your hand:" << std::endl;
        print_hand(hand, 0, false);

        std::cout << "The banker got a pontoon! ";
        hand_payout(-hand.bet * 2);
        std::cout << std::endl;

        after_game();
        return;
    }

    // The player wins if only they got a pontoon. And also earn double their original bet.
    if (player_value == 21 && banker_value != 21) {
        hand.done = true;
        hand.pontoon = true;

        print_hand(banker_hand, 0, true);

        std::cout << "Your hand:" << std::endl;
        print_hand(hand, 0, false);

        std::cout << "You got a pontoon! ";
        hand_payout(hand.bet * 2);
        std::cout << std::endl;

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
    // 4 hands is often the limit in Pontoon (I think).
    Hand hands[4];

    Hand banker_hand;

    short active_hands = 1;

    std::cout << std::endl << "You have: "<< credits << " credits. How much do you want to bet?" << std::endl;
    betting(hands[0].bet);

    clear_console();

    // Hands cards to the banker.
    for (int i = 0; i < 2; i++) {
        banker_hand.cards.push_back(pick_card());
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
            std::cout << std::endl;
            print_hand(hands[current_hand], current_hand, false);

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
            else { break; }
        }
        else { current_hand++; }
    }

    // For each active deck, do the shenanigans of sticking, twisting, doubling, blablabla bleleble bliblibli.
    while (true) {

        // Repeat logic for all hands.
        for (int i = 0; i < active_hands; i++) {
            clear_console();

            // Print out hands for the player to review.
            for (int i = 0; i < active_hands; i++) {
                print_hand(hands[i], i, false);
            }

            // Skip if the hand is done playing.
            if (hands[i].done) { continue; }

            std::cout << "Hand " << i + 1 << ": Do you want to:" << std::endl;          

            // Allow twisting unless the hand was doubled (otherwise replace it with forfeit).
            if (!hands[i].doubled) {
                std::cout << "(A): Twist" << std::endl;
            }
            else {
                std::cout << "(A): Forfeit" << std::endl;
            }

            // You can stick only if you got at least 15, or anytime if you doubled.
            bool can_stick = get_hand_value(hands[i]) >= 15 || hands[i].doubled;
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

                // Twist.
                if ((choice == "A" || choice == "a") && !hands[i].doubled) {
                    hands[i].cards.push_back(pick_card());
                    break;
                }

                // Forfeit.
                else if ((choice == "A" || choice == "a") && hands[i].doubled) {
                    hands[i].forfeited = true;
                    hands[i].done = true;

                    hands[i].bet /= 2;

                    break;
                }

                // Stick.
                else if ((choice == "B" || choice == "b") && can_stick) {
                    hands[i].done = true;
                    break;
                }

                // Double.
                else if ((choice == "C" || choice == "c") && !hands[i].doubled) {
                    hands[i].bet *= 2;
                    hands[i].doubled = true;

                    hands[i].cards.push_back(pick_card());

                    break;
                }

                else {
                    std::cout << std::endl << "Please enter a valid input: ";
                }
            }

            std::cout << std::endl;

        }

        bool done_playing = true;

        // Check each hand for a bust or 21, also automatically force hands that have 5 cards to stick. Also checks if all hands are done playing.
        for (int i = 0; i < active_hands; i++) {
            short value = get_hand_value(hands[i]);

            if (value > 21) {
                hands[i].done = true;
                hands[i].busted = true;
            }
            else if (value == 21) {
                hands[i].done = true;
                hands[i].goal = true;
            }

            if (value < 21 && hands[i].cards.size() == 5) {
                hands[i].done = true;
            }

            done_playing = done_playing && hands[i].done;
        }

        // If after the previous loop done_playing is still true, it means all hands must have been flagged as done, so now we can finish up the game.
        if (done_playing) {
            clear_console();

            short banker_value = get_hand_value(banker_hand);

            // Reminder for the future, try and make the banker a bit smarter by reading the player's moves 
            // rather than just picking until it gets to 17 or above.
            while (banker_value < 17) {
                banker_hand.cards.push_back(pick_card());
                banker_value = get_hand_value(banker_hand);
            }

            // Check if the banker got a 21, busted, or neither.
            if (banker_value == 21) {
                banker_hand.done = true;
                banker_hand.goal = true;
            }
            else if (banker_value > 21) {
                banker_hand.done = true;
                banker_hand.busted = true;
            }
            else {
                banker_hand.done = true;
            }

            print_hand(banker_hand, 0, true);

            // Now for each hand we check how it compares to what the banker got.
            for (int i = 0; i < active_hands; i++) {
                print_hand(hands[i], i, false);
                
                // If you busted or forfeited you lose.
                if (hands[i].busted || hands[i].forfeited) {
                    hand_payout(-hands[i].bet);
                }

                // If the banker busted while your hand is still valid, you win.
                else if (banker_hand.busted && !hands[i].busted && !hands[i].forfeited) {
                    hand_payout(hands[i].bet);
                }

                // If neither player nor banker busted, then theres a few conditions to determine who wins.
                else if (!hands[i].busted && !hands[i].forfeited && !banker_hand.busted) {

                    bool player_win = false;

                    // Check if the player and the banker have a 5 card trick.
                    bool player_trick = hands[i].cards.size() == 5;
                    bool banker_trick = banker_hand.cards.size() == 5;

                    // Check if you have a higher value hand.
                    bool better_hand_value = get_hand_value(hands[i]) > get_hand_value(banker_hand);

                    // If either has the 5 card trick while the other doesn't, then it's an automatic win for the one
                    // who has it.
                    if (player_trick != banker_trick) {
                        player_win = player_trick;
                    }
                    // If neither have it or both have it, then who has the highest value hand matters.
                    else {
                        player_win = better_hand_value;
                    }

                    if (player_win) {
                        hand_payout(hands[i].bet);
                    } else { hand_payout(-hands[i].bet); }
                    
                }

                std::cout << std::endl << std::endl;

            }

            after_game();

            break;
        }
    }
}