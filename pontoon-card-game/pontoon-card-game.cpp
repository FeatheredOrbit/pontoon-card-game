#include <iostream>
#include <vector>
#include <string>
#include <string_view>
#include <algorithm>
#include <random>
#include <utility>
#include <limits>
#include <format>
#include <sstream>

// I want this to be cross platform for personal use so I use ifdef. Windows seems to be the only one not using utf8 out of the box.
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX // Otherwise it collides with std::numeric_limits::max().
#endif
#include <windows.h>
#endif

// Namespace to store text that is used often, or just text that takes up a lot of space and I don't want it in the way of functions. Also raw strings look ugly
// with how they indent.
namespace TextStuff {
    const std::string& MENUTEXT = R"(|| PONTOON ||

    A: New Game
    B: Help
    C: About
    D: Exit Game

Please input your choice: )";

    const std::string& INVALIDMENUTEXT = "Please enter a valid input: ";

    // Tiny miny card.
    const std::string& Card = R"(
+-----+
|v1   |
|  s  |
|   v2|
+-----+)";

    const std::string& ABOUTTEXT = R"(Pontoon

Version: 1.0.0
Finished on: 25/12/2026

Link to source: https://github.com/FeatheredOrbit/pontoon-card-game.git

Resources used: https://news.williamhill.com/casino-guides/how-to-play-pontoon-a-beginners-guide/ 
                https://www.pagat.com/banking/pontoon.html)";

    const std::string& HELPTEXT1 = R"(||||             ||||
|||| HOW TO PLAY ||||
||||             ||||

|| Bare Minimum To Know ||

    - You start with 1000 credits.
    - Before a game you have to bet at least 10 credits.
    - You can bet whatever you want as long as you have the credits.
    - If you run out of credits you have to restart the program.

The game uses the standard 52-card deck.)";

    const std::string& HELPTEXT2 = R"(|| Starting A Game ||

At the start 2 cards will be dealt to you and the banker. 
The banker's cards won't be visible until the end, yours will be.
At this moment, either you or the banker or both can get a pontoon (consisting of an Ace and any 10-value card), 
in which the game immediately checks for a win:
    
    - If you get a pontoon and the banker doesn't, 
      you win and get rewarded double your original bet.
    - If the banker gets a pontoon, you lose regardless of if you have one or not, 
      and also lose double your original bet.

If no one gets a pontoon, the game continues as normal.)";

    const std::string& HELPTEXT3 = R"(|| Available Actions ||

Depending on your hand, you can choose from an of these actions:
    
    | Stick |
    - Stop drawing cards and keep your hand as in. 
    - Available only after doubling or when your hand value is at least 15.

    | Twist |
    - Draw another card to increase the value of your hand. 
    - Always available unless you've doubled.

    | Split |
    - Splits your first 2 cards into 2 separate hands with the same bet if they are of equal value, or if they are both aces, 
      as long as you have enough credits. 
    - The new hands will receive an additional card. 
    - To split again the hand must have exactly 2 cards of equal value. 
    - You can split up to 3 times, resulting in 4 hands. 
    - Split aces will receive only one additional card and cannot be played further.

    | Double |
    - Double the bet on your hand. 
    - You can only double once, as long as you have enough credits to do so.
    - After doubling your only options will be forfeit and stick. Doubling will drop any Ace's value to 1.

    | Forfeit |
    - Only available after doubling. 
    - Immediately ends the hand, and will count as a immediate loss.
    - You only lose your original bet, rather than risking double the bet by sticking.)";

    const std::string& HELPTEXT4 = R"(|| Hand Rules ||

Any hand will once:

    - It gets a pontoon.
    - Reaches 21.
    - Busts / goes over 21.
    - Gets a 5-card trick, which is getting 5 cards without busting.
    - You stick.
    - You forfeit.

A bust will result in an automatic loss for that hand.
A 5-card trick can beat regular hands regardless of their value.
A pontoon is an automatic win unless the banker has one too, it's gotten through an Ace and a 10-value card when carda are first dealt.)";

    const std::string& HELPTEXT5 = R"(|| The Banker's Turn ||

When you are done playing with all your hands, it will be the banker's turn to play.
Once its the banker's turn, they will try and get the best possible hand by judging your actions, bets and number of cards per hand.
They are not immune to busts. )";

    const std::string& HELPTEXT6 = R"(|| Win Conditions ||

Once the banker's turn is over, your hands are compared to the banker's.
There are a few conditions that will declare your hand the winner:

    - If the banker busted and your hand didn't bust nor was forfeited.
    - You have a 5 card trick and the banker doesn't.
    - You both have the trick, or you both don't have the trick, but you have a higher value hand.

If any of these is true, then congratulations! Your hand won! )";

    const std::string& HELPTEXT7 = R"(|| Wins And Losses ||

    - Pontoon victory: You win double your bet.
    - Pontoon loss: You lose double your bet.
    - Standard victory: You win the bet placed on that hand.
    - Standard loss: You lose your bet placed on that hand.
    - Doubled win: You gain double your bet.
    - Doubled loss: You lose double your bet.
    - Forfeit: Lose only the original bet despite doubling it.

)";

    // Keeps all the views to each chapter of the help menu in one place so it's easy going back and forth.
    const std::string HELPTEXT[7] = { HELPTEXT1, HELPTEXT2, HELPTEXT3, HELPTEXT4, HELPTEXT5, HELPTEXT6, HELPTEXT7 };
}

enum GameState {
    Menu,
    Play,
    Help,
    About,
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

    // Member function that returns the symbol of the suit of the card.
    std::string getSuit() {
        switch (suit) {
        case Spades:
            return "♠";

        case Hearts:
            return "♥";

        case Diamonds:
            return "♦";

        case Clubs:
            return "♣";
        }
    }

    // Member function that returns the the face of the card as a string.
    std::string getFace() {
        switch (face) {
        case NumberedCard:
            // In case of a numbered card we print the number rather than the name of the face.
            return std::to_string(value);

        case Ace:
            return "A";

        case Jack:
            return "J";

        case Queen:
            return "Q";

        case King:
            return "K";
        }
    }

    // Prints the card using ASCII art.
    std::string fancyCard() {
        std::string card = std::string{TextStuff::Card};

        // v1 and v2 will be the value of the card in case it's a numbered card.
        // Add a trailing space behind v1 and in front of v2 if it's less that 2 characters in size, so that the card looks neat all the time.

        std::string v1 = getFace();
        std::string v2 = getFace();

        bool numbered_card = face == Face::NumberedCard;
        if (value < 10 || !numbered_card) {
            v1 += " "; 
            v2 = " " + v2;
        }

        // Replaces placeholders with the suit and value of the card.
        card.replace(card.find("s"), 1, getSuit());
        card.replace(card.find("v1"), 2, v1);
        card.replace(card.find("v2"), 2, v2);

        return card;

    }
};

// Convenience struct to not have to work with 50 moving parts.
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

constexpr int DECK_SIZE = 52;
std::vector<Card> deck;

// Convenience array to generate the deck more easily.
constexpr Card::Suits suitsList[4] = {
    Card::Suits::Spades,
    Card::Suits::Hearts,
    Card::Suits::Diamonds,
    Card::Suits::Clubs
};
constexpr Card::Face cardFaceList[5] = {
    Card::Face::NumberedCard,
    Card::Face::Ace,
    Card::Face::Jack,
    Card::Face::Queen,
    Card::Face::King
};

// For betting. Run out and you have to restart.
short credits = 1000; 

// I hate how cluttered the console gets.
static void clear_console() {
    std::cout << "\x1B[2J\x1B[H" << std::flush;
}

// Little menu prompt after a game has ended.
static void after_game() {
    std::string choice;

    std::cout << "Game over!";

    if (credits <= 0) {
        std::cout << " You ran out of credits, please reset the game to refill them.";

        std::exit(0);
    }

    std::cout << " Do you want to play again(A), or go back to the main menu(B) ? Please input your choice: ";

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

            std::cout << TextStuff::INVALIDMENUTEXT;

        }

    }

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
        else if (hand.goal) { std::cout << "21"; }
        else if (hand.done) { std::cout << "Done Playing"; }
        else if (hand.pontoon) { std::cout << "Pontoon"; }
        else { std::cout << "In Play"; }

        std::cout << ")" << std::endl;
    }

    // Finds how many rows there are in the card by counting new line characters.
    int num_of_rows = std::count(TextStuff::Card.begin(), TextStuff::Card.end(), '\n') + 1;

    // Below I use std::readline, which is easy to use but works by moving characters over from a source to another until it encounters a newline, so the original
    // source must stay constant while reading otherwise the thingy just keeps reading the first row of every card.
    std::vector<std::istringstream> printed_cards;
    for (Card card : hand.cards) {
        printed_cards.push_back(std::istringstream(card.fancyCard()));
    }

    // This way cards are printed side by side rather than one below the other, so the user doesn't have to scroll much in the terminal.
    // It essentially prints 1 row from each card at a time, before moving to a new line, this way the end result looks like they sit side by side.
    // I'm surprised it took me like 5 mins to come up with this I love when my brain just works.
    for (int row = 0; row < num_of_rows; row++) {
        for (int card = 0; card < hand.cards.size(); card++) {
            std::string card_row;
            std::getline(printed_cards[card], card_row);

            // Set background to be white.
            std::cout << "\033[47m";

            // Find out what color for the row depending on the suit of the card.
            // Hearts and Diamonds get printed red, Spades and Clubs black.
            if (hand.cards[card].suit == Card::Suits::Hearts || hand.cards[card].suit == Card::Suits::Diamonds) {
                std::cout << "\033[31m";
            }
            else {
                std::cout << "\033[30m";
            }


            std::cout << card_row;

            // Reset colors back to normal and add a bit of space for the next row.
            std::cout << "\033[0m" << "  ";
        }

        std::cout << std::endl;
    }

    std::cout << std::endl;
}

// Calculates the value of the hand given.
static short get_hand_value(Hand& hand) {
    short value = 0;

    // Keeps track of aces in hand.
    short aces = 0;

    for (Card card : hand.cards) {
        value += card.value;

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

// Checks for a pontoon and returns whether one happened.
static bool pontoon_check(Hand& hand, Hand& banker_hand) {
    clear_console();

    short player_value = get_hand_value(hand);
    short banker_value = get_hand_value(banker_hand);

    bool pontooned = banker_value == 21 || player_value == 21;

    // If the banker gets a pontoon they win, regardless of if the player got one too or not. And you also lose double your bet.
    if (banker_value == 21) {
        print_hand(banker_hand, 0, true);

        std::cout << "Your hand:" << std::endl;
        print_hand(hand, 0, false);

        std::cout << "The banker got a pontoon! ";
        hand_payout(-hand.bet * 2);
        std::cout << std::endl;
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
    }

    return banker_value == 21 || player_value == 21;
}

// Picks and returns the next card in the deck.
static Card pick_card() {
    Card card = deck[0];

    deck.erase(deck.begin());

    return card;
}

// Function that handles betting.
static void betting(short& bet) {
    while (true) {

        if (!(std::cin >> bet)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << std::endl << "Please input a valid whole number: ";

            continue;
        }

        if (bet < 10) {
            std::cout << std::endl << "Be for real bet at least 10 credits: ";

            continue;
        }

        if (bet > credits) {
            std::cout << std::endl << "You don't have enough credits to bet that much! Try again: ";

            continue;
        }

        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        break;
    }
}

// Handles splitting a hand.
static void split_hand(Hand(&hands)[4], short current_hand, short& active_hands) {
    // Check if an ace split is possible. If so, split as usual, but lock both split decks so that they can't play anymore.
    bool ace_split = hands[current_hand].cards[0].face == Card::Face::Ace && hands[current_hand].cards[1].face == Card::Face::Ace;
    if (ace_split) {
        hands[current_hand].done = true;
        hands[active_hands].done = true;
    }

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

// Special screen for when you forfeit on your first and only hand.
static void forfeited(Hand& hand) {
    clear_console();

    std::cout << "Your hand:" << std::endl;
    print_hand(hand, 0, false);

    std::cout << "You forfeited! ";
    hand_payout(-hand.bet);
    std::cout << std::endl;

    after_game();
    return;
}

// Promts the user to choose what to do with their hand (Stick, Twist, Split, Double, Forfeit, blablabla blebleble).
static void play_hand(Hand(&hands)[4], int current_hand, short& active_hands, int& debt) {
    int credits_available = credits - debt;

    // Checks if there are enough credits left to allow splitting or doubling.
    bool enough_creds = credits_available > hands[current_hand].bet;

    std::cout << "Hand " << current_hand + 1 << " (Remaining credits: " << credits_available;

    if (!enough_creds) { std::cout << " || Split/Double Disabled"; }

    std::cout << ")." << std::endl;

    std::cout << "Do you want to : " << std::endl;

    // Allow twisting unless the hand was doubled (otherwise replace it with forfeit).
    if (!hands[current_hand].doubled) {
        std::cout << "(A): Twist" << std::endl;
    }
    else {
        std::cout << "(A): Forfeit" << std::endl;
    }

    // You can stick only if you got at least 15, or anytime if you doubled.
    bool can_stick = get_hand_value(hands[current_hand]) >= 15 || hands[current_hand].doubled;
    if (can_stick) {
        std::cout << "(B): Stick" << std::endl;
    }

    // Add doubling if it wasn't done before for this hand and there are enough credits.
    if (!hands[current_hand].doubled && enough_creds) {
        std::cout << "(C): Double" << std::endl;
    }

    // Add splitting if the first and second card have the same value, there aren't more than 2 cards, and there are enough credits. 
    bool can_split = hands[current_hand].cards[0].value == hands[current_hand].cards[1].value && hands[current_hand].cards.size() == 2;
    if (can_split && enough_creds) {
        std::cout << "(D): Split" << std::endl;
    }

    std::cout << std::endl;

    std::string choice;

    std::cout << "Please input your choice: ";

    while (true) {
        std::getline(std::cin, choice);

        // Twist.
        if ((choice == "A" || choice == "a") && !hands[current_hand].doubled) {
            hands[current_hand].cards.push_back(pick_card());
            break;
        }

        // Forfeit.
        else if ((choice == "A" || choice == "a") && hands[current_hand].doubled) {
            hands[current_hand].forfeited = true;
            hands[current_hand].done = true;

            hands[current_hand].bet /= 2;
            break;
        }

        // Stick.
        else if ((choice == "B" || choice == "b") && can_stick) {
            hands[current_hand].done = true;
            break;
        }

        // Double.
        else if ((choice == "C" || choice == "c") && !hands[current_hand].doubled && enough_creds) {
            hands[current_hand].bet *= 2;
            hands[current_hand].doubled = true;

            hands[current_hand].cards.push_back(pick_card());
            break;
        }

        // Split.
        else if ((choice == "D" || choice == "d") && can_split && enough_creds) {
            split_hand(hands, current_hand, active_hands);
            break;
        }
        else {
            std::cout << std::endl << TextStuff::INVALIDMENUTEXT;
        }
    }
}

// finds out whether the hand is hard or not (Hard is when there are no Aces or all the Aces dropped to a value of 1).
// It uses the exact same algorythm as get_hand_value().
static bool is_hand_hard(Hand& hand) {
    short value = 0;

    // Keeps track of aces in hand.
    short aces = 0;

    for (Card card : hand.cards) {
        value += card.value;

        if (card.face == Card::Face::Ace) {
            aces++;
        }
    }

    while (value > 21 && aces > 0) {
        value -= 10;
        aces--;
    }

    return aces == 0;
}

// Function that handles all of the banker's turn.
static void banker_play(Hand(&hands)[4], Hand& banker_hand) {
    short banker_value = get_hand_value(banker_hand);

    // We need the total bet of the player.
    short bet = 0;

    for (Hand hand : hands) {
        bet += hand.bet;
    }

    // Multiple factors will affect whether the banker will twist or not.
    bool will_twist = false;

    while (true) {
        if (will_twist) {
            banker_hand.cards.push_back(pick_card());
            banker_value = get_hand_value(banker_hand);
        }

        // Before doing anything check if the banker got a 21, busted or got a 5 card trick.
        if (banker_value == 21) {
            banker_hand.done = true;
            banker_hand.goal = true;
        }
        else if (banker_value > 21) {
            banker_hand.done = true;
            banker_hand.busted = true;
        }
        else if (banker_hand.cards.size() == 5) {
            banker_hand.done = true;
        }

        if (banker_hand.done) { break; }

        // The banker will play more aggressively once the total bet rises to above 150.
        // They will aim 1 point higher than usual, and will also dare for 5 card tricks more often.
        bool aggressive = bet >= 150;

        short goal_value = 17 + 1 * aggressive;
        short hand_value = get_hand_value(banker_hand);

        bool is_hard = is_hand_hard(banker_hand);

        // If the banker has 4 cards on a soft hand, then they will twist for a guaranteed 5 card trick.
        if (!is_hard && banker_hand.cards.size() == 4) {
            will_twist = true;
            continue;
        }

        // If the banker reached a 19 or a 20, they will stick regardless of having a soft or weak hand, since there isn't much better apart from a 21, which isn't
        // worth risking for. Unless aggressive is true, in which they will twist if they hold a soft hand.
        if (hand_value == 19 || hand_value == 20) {
            will_twist = false || (aggressive && !is_hard);
            banker_hand.done = !(false || (aggressive && !is_hard));
            continue;
        }

        // If the banker reached or surpassed the goal value, they should stick on a strong hand and twist on a soft hand.
        if (hand_value >= goal_value) {
            will_twist = !is_hard;
            banker_hand.done = is_hard;
            continue;
        }

        // If no special condition happened then just twist normally.
        will_twist = true;
    }
}

// Special screen for when your first and only hand busts.
static void busted(Hand& hand) {
    clear_console();

    std::cout << "Your hand:" << std::endl;
    print_hand(hand, 0, false);

    std::cout << "You busted! ";
    hand_payout(-hand.bet);
    std::cout << std::endl;

    after_game();
    return;
}

// Checks if the player won or not and handles the aftermath.
static void win_check(Hand(&hands)[4], Hand& banker_hand, short& active_hands) {
    clear_console();

    banker_play(hands, banker_hand);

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
            }
            else { hand_payout(-hands[i].bet); }

        }

        std::cout << std::endl << std::endl;

    }

    after_game();
}

// Handles the loop of the game.
static void game_loop() {
    // 4 hands is often the limit in Pontoon (I think).
    Hand hands[4];

    Hand banker_hand;

    short active_hands = 1;

    std::cout << std::endl << "You have: " << credits << " credits. How much do you want to bet?" << std::endl;
    betting(hands[0].bet);

    // Deal the cards.
    for (int i = 0; i < 2; i++) {
        hands[0].cards.push_back(pick_card());
        banker_hand.cards.push_back(pick_card());
    }

    // Check for pontoons.
    if (pontoon_check(hands[0], banker_hand)) {
        after_game();
        return;
    }

    // Repeat logic for all hands.
    for (int i = 0; i < active_hands; i++) {

        // Play with this hand until all they way before moving on.
        while (!hands[i].done) {
            clear_console();

            int debt = 0;

            // Print out hands for the player to review. Also check total debt.
            for (int i = 0; i < active_hands; i++) {
                print_hand(hands[i], i, false);

                debt += hands[i].bet;
            }

            play_hand(hands, i, active_hands, debt);

            // Check all hands to see if they are done playing, checking them all makes sure that in cases such as splitting a hand
            // ans then new split hand getting a 21 but not showing up as so until you play with it.
            for (Hand hand : hands) {
                
                // The hand will be locked if it busted, got 21, got a 5 card trick or was forfeited.
                short value = get_hand_value(hands[i]);

                if (value > 21) {
                    hands[i].done = true;
                    hands[i].busted = true;

                    // If there is only one hand then display a special screen when busting.
                    if (active_hands == 1) {
                        busted(hands[i]);
                        return;
                    }
                }
                else if (value == 21) {
                    hands[i].done = true;
                    hands[i].goal = true;
                }

                if (value < 21 && hands[i].cards.size() == 5) {
                    hands[i].done = true;
                }

                // Check if the player forfeited on their one and only hand to bring up a special forfeit screen.
                if (hands[i].forfeited && active_hands == 1) {
                    forfeited(hands[i]);
                    return;
                }
            }
            
            std::cout << std::endl;
        }
    }

    win_check(hands, banker_hand, active_hands);
}

// Function that builds and shuffles the deck.
static void new_game() {

    deck.clear();

    Card card = Card(Card::Suits::Clubs, Card::Face::Ace, 0);

    // Those array let me build the deck more easily.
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

                // In case of ACEs we default to 11, they will be counted as 1 if they cause a bust or when you double.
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
    for (int i = DECK_SIZE - 1; i >= 1; i--) {
        std::uniform_int_distribution<> distrib(0, i);

        int j = distrib(rng);

        std::swap(deck[i], deck[j]);
    }

    game_loop();
}

// The starting menu of the game.
static void menu()
{
    std::string menu_choice;

    std::cout << TextStuff::MENUTEXT;

    while (true) {

        std::getline(std::cin, menu_choice);

        if (menu_choice == "a" || menu_choice == "A") {
            game_state = GameState::Play;
            return;
        }
        else if (menu_choice == "b" || menu_choice == "B") {
            game_state = GameState::Help;
            return;
        }
        else if (menu_choice == "c" || menu_choice == "C") {
            game_state = GameState::About;
            return;
        }
        else if (menu_choice == "d" || menu_choice == "D") {
            game_state = GameState::Exit;
            return;
        }
        else {

            std::cout << TextStuff::INVALIDMENUTEXT;

        }

    }

}

// Displays the help menu and handles moving between its chapters.
static void help() {
    int current_chapter = 0;

    // There are 7 chapters, but -1 because it counts from 0.
    int max_chapters = 6;

    bool quit = false;

    while(!quit) {
        clear_console();
        
        std::cout << TextStuff::HELPTEXT[current_chapter];
       
        std::cout << std::endl << std::endl << "What do you want to do?" << std::endl;

        // Only allow moving to the next or previous chapter if there is a next or previous chapter.
        if (current_chapter < max_chapters) {
            std::cout << "(A): Next Chapter" << std::endl;
        }

        if (current_chapter > 0) {
            std::cout << "(B): Previous Chapter" << std::endl;
        }

        std::cout << "(C): Back to Menu" << std::endl;

        std::cout << "Please input your choice: ";

        std::string choice;

        while (true) {

            std::getline(std::cin, choice);

            if ((choice == "A" || choice == "a") && current_chapter < max_chapters) {
                current_chapter++;
                break;
            }
            else if ((choice == "B" || choice == "b") && current_chapter > 0) {
                current_chapter--;
                break;
            }
            else if (choice == "C" || choice == "c") {
                quit = true;
                game_state = GameState::Menu;
                break;
            }
            else {
                std::cout << TextStuff::INVALIDMENUTEXT;
            }

        }

    }
}

// Displays the about menu.
static void about() {
    std::cout << TextStuff::ABOUTTEXT << std::endl << std::endl; 

    std::cout << std::endl << std::endl << "What do you want to do?" << std::endl;
    std::cout << "(A): Back to Menu" << std::endl;
    std::cout << "Please input your choice: ";

    std::string choice;

    while (true) {
        std::getline(std::cin, choice);

        if ((choice == "A" || choice == "a")) {
            game_state = GameState::Menu;
            break;
        } else {
            std::cout << TextStuff::INVALIDMENUTEXT;
        }
    }
}

int main()
{
    // Set the terminal output to use utf8.
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif

    game_state = GameState::Menu;

    // States make it simple to move around the program.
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

            case GameState::Help:
                clear_console();
                help();
                break;

            case GameState::About:
                clear_console();
                about();
                break;
        }
    }

    return 0;
}
