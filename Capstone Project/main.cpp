#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
#include <stdexcept>
#include <fstream>
#include <limits>

#ifdef _WIN32
#include <windows.h> // Enables UTF-8 icons & ANSI colors in Windows Terminal
#endif

using namespace std;

// ============================================================================
// ANSI Color Codes for Modern Console UI
// ============================================================================
namespace Color
{
    const string RESET = "\033[0m";
    const string BOLD = "\033[1m";
    const string RED = "\033[91m";     // Bright Red (Hearts, Diamonds, Errors)
    const string GREEN = "\033[92m";   // Bright Green (Wins)
    const string YELLOW = "\033[93m";  // Bright Yellow (Headers, Highlights)
    const string BLUE = "\033[94m";    // Bright Blue (Turn info)
    const string MAGENTA = "\033[95m"; // Bright Magenta (Bot actions)
    const string CYAN = "\033[96m";    // Bright Cyan (Spades, Clubs, Prompts)
}

// ============================================================================
// [OOP ELEMENT 1: Templates]
// Generic template function to display any collection of items with index
// ============================================================================
template <typename T>
void displayIndexedHand(const vector<T> &items)
{
    for (size_t i = 0; i < items.size(); ++i)
    {
        cout << Color::BOLD << "  " << (i + 1) << ". " << Color::RESET << items[i] << "\n";
    }
}

// ============================================================================
// Card Class: Represents a single playing card with suit icon & color
// ============================================================================
class Card
{
private:
    string suit;
    string icon;
    string rank;
    int value;
    bool isRedSuit;

public:
    Card(string s, string ic, string r, int v, bool red)
        : suit(s), icon(ic), rank(r), value(v), isRedSuit(red) {}

    int getValue() const { return value; }
    string getRank() const { return rank; }

    // [OOP ELEMENT 2: Static Polymorphism (Operator Overloading)]
    // Overloading '>' and '<<' operators for comparing and printing Card objects
    bool operator>(const Card &other) const
    {
        return value > other.value;
    }

    friend ostream &operator<<(ostream &os, const Card &c)
    {
        string suitColor = c.isRedSuit ? Color::RED : Color::CYAN;
        os << suitColor << Color::BOLD << "[" << c.rank << " " << c.icon << " " << c.suit
           << Color::RESET << " | Power: " << Color::YELLOW << c.value << Color::RESET << suitColor << "]" << Color::RESET;
        return os;
    }
};

// ============================================================================
// [OOP ELEMENT 3: Class Composition & STL Containers/Algorithms]
// Deck class "has-a" vector of Card objects (Composition)
// ============================================================================
class Deck
{
private:
    vector<Card> cards; // STL Container

public:
    Deck()
    {
        reset();
    }

    void reset()
    {
        cards.clear();
        struct SuitInfo
        {
            string name;
            string icon;
            bool isRed;
        };

        vector<SuitInfo> suits = {
            {"Hearts", u8"♥", true},
            {"Diamonds", u8"♦", true},
            {"Clubs", u8"♣", false},
            {"Spades", u8"♠", false}};

        vector<pair<string, int>> ranks = {
            {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6}, {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10}, {"Jack", 11}, {"Queen", 12}, {"King", 13}, {"Ace", 14}};

        for (const auto &s : suits)
        {
            for (const auto &r : ranks)
            {
                cards.emplace_back(s.name, s.icon, r.first, r.second, s.isRed);
            }
        }
        shuffleDeck();
    }

    void shuffleDeck()
    {
        // STL Algorithm: std::shuffle with Mersenne Twister RNG
        static mt19937 rng(static_cast<unsigned int>(time(nullptr)));
        shuffle(cards.begin(), cards.end(), rng);
    }

    Card drawCard()
    {
        if (cards.empty())
        {
            throw runtime_error("Deck is empty! Cannot draw more cards.");
        }
        Card topCard = cards.back();
        cards.pop_back();
        return topCard;
    }
};

// ============================================================================
// [OOP ELEMENT 4: Inheritance & Dynamic Polymorphism]
// Abstract Base Class 'Player' with pure virtual function 'chooseCard()'
// ============================================================================
class Player
{
protected:
    string name;
    vector<Card> hand; // Composition: Player has-a hand of Cards
    int score;

public:
    Player(string n) : name(n), score(0) {}
    virtual ~Player() = default;

    string getName() const { return name; }
    int getScore() const { return score; }
    void addPoint() { score++; }
    void resetPlayer()
    {
        hand.clear();
        score = 0;
    }

    void receiveCard(const Card &c)
    {
        hand.push_back(c);
    }

    bool hasCards() const
    {
        return !hand.empty();
    }

    void showHand() const
    {
        cout << "\n"
             << Color::YELLOW << Color::BOLD << name << "'s Available Cards:" << Color::RESET << "\n";
        displayIndexedHand(hand); // Uses Template function
    }

    // Pure virtual function -> Enables Dynamic Polymorphism at runtime
    virtual Card chooseCard() = 0;
};

// ============================================================================
// Derived Class 1: HumanPlayer (Selects card number via keyboard input)
// ============================================================================
class HumanPlayer : public Player
{
public:
    HumanPlayer(string n) : Player(n) {}

    // [OOP ELEMENT 5: Exception Management]
    // Validates card index selection and handles non-numeric or out-of-range input
    Card chooseCard() override
    {
        showHand();
        while (true)
        {
            try
            {
                cout << Color::CYAN << name << ", select a card number to play (1-" << hand.size() << "): " << Color::RESET;
                int choice;
                if (!(cin >> choice))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    throw invalid_argument("Invalid input! Please enter a valid card number.");
                }

                if (choice < 1 || choice > static_cast<int>(hand.size()))
                {
                    throw out_of_range("Card number out of range! Choose between 1 and " + to_string(hand.size()) + ".");
                }

                Card selected = hand[choice - 1];
                hand.erase(hand.begin() + (choice - 1));
                return selected;
            }
            catch (const exception &e)
            {
                cout << Color::RED << Color::BOLD << "[Error] " << e.what() << Color::RESET << "\n";
            }
        }
    }
};

// ============================================================================
// Derived Class 2: ComputerPlayer (Follows strategy: plays its strongest card)
// ============================================================================
class ComputerPlayer : public Player
{
public:
    ComputerPlayer(string n = "Computer Bot") : Player(n) {}

    // Bot strategy: Finds and plays the highest-value card in its hand
    Card chooseCard() override
    {
        size_t bestIdx = 0;
        for (size_t i = 1; i < hand.size(); ++i)
        {
            if (hand[i] > hand[bestIdx])
            { // Uses overloaded '>' operator
                bestIdx = i;
            }
        }
        Card selected = hand[bestIdx];
        hand.erase(hand.begin() + bestIdx);
        return selected;
    }
};

// ============================================================================
// [OOP ELEMENT 6: External File Streams]
// GameEngine manages 5-turn match flow and logs final results to a text file
// ============================================================================
class GameEngine
{
private:
    Deck deck;
    Player *human;    // Base class pointer for Dynamic Polymorphism
    Player *computer; // Base class pointer for Dynamic Polymorphism
    int matchNumber;
    const string logFileName = "game_history.txt";

    void logResultToFile(const string &summary)
    {
        ofstream outFile(logFileName, ios::app);
        if (!outFile.is_open())
        {
            cerr << Color::RED << "[Warning] Could not open " << logFileName << " to save history.\n"
                 << Color::RESET;
            return;
        }
        outFile << "Match " << matchNumber << ": " << summary << "\n";
        outFile.close();
    }

public:
    GameEngine(string playerName) : matchNumber(0)
    {
        human = new HumanPlayer(playerName);
        computer = new ComputerPlayer("Computer Bot");
    }

    ~GameEngine()
    {
        delete human;
        delete computer;
    }

    void playMatch()
    {
        matchNumber++;
        deck.reset();
        human->resetPlayer();
        computer->resetPlayer();

        // Deal 5 cards to each player
        for (int i = 0; i < 5; ++i)
        {
            human->receiveCard(deck.drawCard());
            computer->receiveCard(deck.drawCard());
        }

        cout << "\n"
             << Color::YELLOW << Color::BOLD
             << "======================================================\n"
             << "        MATCH " << matchNumber << " (5-Card Battle - Higher Card Wins)\n"
             << "======================================================" << Color::RESET << "\n";

        int turn = 1;
        while (human->hasCards() && computer->hasCards())
        {
            cout << "\n"
                 << Color::BLUE << Color::BOLD << "--- Turn " << turn << " of 5 ---" << Color::RESET << "\n";

            // Dynamic Polymorphism: calls HumanPlayer::chooseCard() & ComputerPlayer::chooseCard()
            Card humanCard = human->chooseCard();
            Card compCard = computer->chooseCard();

            cout << "\n"
                 << Color::BOLD << human->getName() << " played : " << Color::RESET << humanCard << "\n";
            cout << Color::MAGENTA << Color::BOLD << computer->getName() << " played: " << Color::RESET << compCard << "\n";

            if (humanCard > compCard)
            {
                human->addPoint();
                cout << Color::GREEN << Color::BOLD << ">>> " << human->getName() << " wins this turn! (+1 Point)" << Color::RESET << "\n";
            }
            else if (compCard > humanCard)
            {
                computer->addPoint();
                cout << Color::RED << Color::BOLD << ">>> " << computer->getName() << " wins this turn! (+1 Point)" << Color::RESET << "\n";
            }
            else
            {
                cout << Color::YELLOW << ">>> Tie turn! (0 Points)" << Color::RESET << "\n";
            }

            cout << Color::BOLD << "Current Score -> " << Color::GREEN << human->getName() << ": " << human->getScore()
                 << Color::RESET << " | " << Color::MAGENTA << computer->getName() << ": " << computer->getScore() << Color::RESET << "\n";
            turn++;
        }

        cout << "\n"
             << Color::YELLOW << Color::BOLD
             << "======================================================\n"
             << "                   FINAL MATCH RESULT\n"
             << "======================================================" << Color::RESET << "\n";

        string outcome;
        if (human->getScore() > computer->getScore())
        {
            outcome = human->getName() + " Wins (" + to_string(human->getScore()) + " - " + to_string(computer->getScore()) + ")";
            cout << Color::GREEN << Color::BOLD << ">>> " << outcome << " <<<" << Color::RESET << "\n";
        }
        else if (computer->getScore() > human->getScore())
        {
            outcome = "Computer Bot Wins (" + to_string(computer->getScore()) + " - " + to_string(human->getScore()) + ")";
            cout << Color::RED << Color::BOLD << ">>> " << outcome << " <<<" << Color::RESET << "\n";
        }
        else
        {
            outcome = "Match Draw (" + to_string(human->getScore()) + " - " + to_string(computer->getScore()) + ")";
            cout << Color::YELLOW << Color::BOLD << ">>> " << outcome << " <<<" << Color::RESET << "\n";
        }

        logResultToFile(outcome);
    }

    void showSavedHistory() const
    {
        ifstream inFile(logFileName);
        cout << "\n"
             << Color::CYAN << Color::BOLD << "--- Saved Match History (" << logFileName << ") ---" << Color::RESET << "\n";
        if (!inFile.is_open())
        {
            cout << Color::YELLOW << "No match history found yet.\n"
                 << Color::RESET;
            return;
        }
        string line;
        while (getline(inFile, line))
        {
            cout << "  " << line << "\n";
        }
        inFile.close();
    }
};

// ============================================================================
// Setup Console for UTF-8 Icons & ANSI Colors on Windows
// ============================================================================
void setupConsole()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        DWORD dwMode = 0;
        if (GetConsoleMode(hOut, &dwMode))
        {
            dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
            SetConsoleMode(hOut, dwMode);
        }
    }
#endif
}

// ============================================================================
// Main Function
// ============================================================================
int main()
{
    setupConsole();

    cout << Color::YELLOW << Color::BOLD
         << "=== C++ OOP Capstone: Card Battle Engine ("
         << Color::CYAN << "♠ " << Color::RED << "♥ ♦ " << Color::CYAN << "♣"
         << Color::YELLOW << ") ===" << Color::RESET << "\n";

    cout << Color::CYAN << "Enter your name: " << Color::RESET;
    string playerName;
    getline(cin, playerName);
    if (playerName.empty())
        playerName = "Player 1";

    GameEngine game(playerName);

    while (true)
    {
        game.playMatch();

        while (true)
        {
            try
            {
                cout << "\n"
                     << Color::CYAN << "Play another match? (y = yes, n = no, h = view history): " << Color::RESET;
                string choice;
                cin >> choice;

                if (choice == "h" || choice == "H")
                {
                    game.showSavedHistory();
                }
                else if (choice == "y" || choice == "Y")
                {
                    break;
                }
                else if (choice == "n" || choice == "N")
                {
                    cout << Color::GREEN << "Thanks for playing! Results saved in 'game_history.txt'.\n"
                         << Color::RESET;
                    return 0;
                }
                else
                {
                    throw invalid_argument("Invalid option! Type 'y', 'n', or 'h'.");
                }
            }
            catch (const exception &e)
            {
                cout << Color::RED << Color::BOLD << "[Error] " << e.what() << Color::RESET << "\n";
            }
        }
    }

    return 0;
}