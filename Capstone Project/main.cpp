#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
#include <stdexcept>
#include <fstream>
#include <limits>

using namespace std;

// ============================================================================
// [OOP ELEMENT 1: Templates]
// Generic template function to safely print any collection of items
// ============================================================================
template <typename T>
void displayCollection(const vector<T>& items, const string& separator = " | ") {
    for (size_t i = 0; i < items.size(); ++i) {
        cout << items[i];
        if (i + 1 < items.size()) cout << separator;
    }
    cout << endl;
}

// ============================================================================
// Card Class: Represents a single playing card
// ============================================================================
class Card {
private:
    string suit;
    string rank;
    int value;

public:
    Card(string s, string r, int v) : suit(s), rank(r), value(v) {}

    int getValue() const { return value; }
    string getRank() const { return rank; }

    // [OOP ELEMENT 2: Static Polymorphism (Operator Overloading)]
    // Overloading '<<' operator to easily print Card objects
    friend ostream& operator<<(ostream& os, const Card& c) {
        os << "[" << c.rank << " of " << c.suit << "]";
        return os;
    }
};

// ============================================================================
// [OOP ELEMENT 3: Class Composition & STL Containers/Algorithms]
// Deck class "has-a" vector of Card objects (Composition)
// ============================================================================
class Deck {
private:
    vector<Card> cards; // STL Container

public:
    Deck() {
        reset();
    }

    void reset() {
        cards.clear();
        vector<string> suits = {"Hearts", "Diamonds", "Clubs", "Spades"};
        vector<pair<string, int>> ranks = {
            {"2", 2}, {"3", 3}, {"4", 4}, {"5", 5}, {"6", 6},
            {"7", 7}, {"8", 8}, {"9", 9}, {"10", 10},
            {"Jack", 10}, {"Queen", 10}, {"King", 10}, {"Ace", 11}
        };

        for (const auto& suit : suits) {
            for (const auto& r : ranks) {
                cards.emplace_back(suit, r.first, r.second);
            }
        }
        shuffleDeck();
    }

    void shuffleDeck() {
        // STL Algorithm: std::shuffle with Mersenne Twister RNG
        static mt19937 rng(static_cast<unsigned int>(time(nullptr)));
        shuffle(cards.begin(), cards.end(), rng);
    }

    Card drawCard() {
        if (cards.empty()) {
            throw runtime_error("Deck is empty! Cannot draw more cards.");
        }
        Card topCard = cards.back();
        cards.pop_back();
        return topCard;
    }
};

// ============================================================================
// [OOP ELEMENT 4: Inheritance & Dynamic Polymorphism]
// Abstract Base Class 'Player' with pure virtual function 'wantsToHit()'
// ============================================================================
class Player {
protected:
    string name;
    vector<Card> hand; // Composition: Player has-a hand of Cards

public:
    Player(string n) : name(n) {}
    virtual ~Player() = default; // Virtual destructor for proper cleanup

    string getName() const { return name; }

    void addCard(const Card& c) {
        hand.push_back(c);
    }

    void clearHand() {
        hand.clear();
    }

    int calculateScore() const {
        int total = 0;
        int aceCount = 0;

        for (const auto& card : hand) {
            total += card.getValue();
            if (card.getRank() == "Ace") {
                aceCount++;
            }
        }

        // Adjust Ace from 11 to 1 if total exceeds 21
        while (total > 21 && aceCount > 0) {
            total -= 10;
            aceCount--;
        }
        return total;
    }

    void showHand(bool hideFirstCard = false) const {
        cout << name << "'s Hand: ";
        if (hideFirstCard && hand.size() >= 2) {
            cout << "[Hidden Card] | " << hand[1] << endl;
        } else {
            displayCollection(hand); // Uses Template function
            cout << "   -> Total Score: " << calculateScore() << endl;
        }
    }

    // Pure virtual function -> Enables Dynamic Polymorphism at runtime
    virtual bool wantsToHit() = 0;
};

// ============================================================================
// Derived Class 1: HumanPlayer (Takes input from user with Exception Handling)
// ============================================================================
class HumanPlayer : public Player {
public:
    HumanPlayer(string n) : Player(n) {}

    // [OOP ELEMENT 5: Exception Management]
    // Validates user input and throws/catches invalid_argument exceptions
    bool wantsToHit() override {
        while (true) {
            try {
                cout << "\n" << name << ", do you want to Hit (h) or Stand (s)? ";
                string input;
                cin >> input;

                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    throw runtime_error("Input stream error.");
                }

                if (input == "h" || input == "H") {
                    return true;
                } else if (input == "s" || input == "S") {
                    return false;
                } else {
                    throw invalid_argument("Invalid choice! Please enter 'h' for Hit or 's' for Stand.");
                }
            } catch (const invalid_argument& e) {
                cout << "[Error] " << e.what() << endl;
            }
        }
    }
};

// ============================================================================
// Derived Class 2: ComputerPlayer (Follows simple rule-based strategy)
// ============================================================================
class ComputerPlayer : public Player {
public:
    ComputerPlayer(string n = "Dealer (Bot)") : Player(n) {}

    // Bot strategy: Always hits if score is below 17, otherwise stands
    bool wantsToHit() override {
        int score = calculateScore();
        if (score < 17) {
            cout << name << " decides to HIT (Score < 17)." << endl;
            return true;
        }
        cout << name << " decides to STAND." << endl;
        return false;
    }
};

// ============================================================================
// [OOP ELEMENT 6: External File Streams]
// GameEngine manages game flow, rules, and saves match logs to a text file
// ============================================================================
class GameEngine {
private:
    Deck deck;
    Player* human;    // Base class pointer for Dynamic Polymorphism
    Player* computer; // Base class pointer for Dynamic Polymorphism
    int roundNumber;
    const string logFileName = "game_history.txt";

    void logResultToFile(const string& resultSummary) {
        ofstream outFile(logFileName, ios::app); // Append mode
        if (!outFile.is_open()) {
            cerr << "[Warning] Could not open " << logFileName << " to save history." << endl;
            return;
        }
        outFile << "Round " << roundNumber << ": " << resultSummary << "\n";
        outFile.close();
    }

public:
    GameEngine(string playerName) : roundNumber(0) {
        human = new HumanPlayer(playerName);
        computer = new ComputerPlayer("Computer Bot");
    }

    ~GameEngine() {
        delete human;
        delete computer;
    }

    void playRound() {
        roundNumber++;
        cout << "\n========================================\n";
        cout << "             ROUND " << roundNumber << "\n";
        cout << "========================================\n";

        deck.reset();
        human->clearHand();
        computer->clearHand();

        // Deal initial 2 cards each
        human->addCard(deck.drawCard());
        computer->addCard(deck.drawCard());
        human->addCard(deck.drawCard());
        computer->addCard(deck.drawCard());

        computer->showHand(true); // Hide first card of dealer
        human->showHand(false);

        // Human turn (Dynamic Polymorphism calls HumanPlayer::wantsToHit)
        while (human->calculateScore() < 21 && human->wantsToHit()) {
            human->addCard(deck.drawCard());
            human->showHand(false);
        }

        int humanScore = human->calculateScore();
        if (humanScore > 21) {
            cout << "\n>>> " << human->getName() << " BUSTED! Computer Bot wins! <<<\n";
            logResultToFile(human->getName() + " Busted (" + to_string(humanScore) + "). Winner: Computer Bot");
            return;
        }

        // Computer turn (Dynamic Polymorphism calls ComputerPlayer::wantsToHit)
        cout << "\n--- Computer Bot's Turn ---\n";
        computer->showHand(false);
        while (computer->calculateScore() < 21 && computer->wantsToHit()) {
            computer->addCard(deck.drawCard());
            computer->showHand(false);
        }

        int compScore = computer->calculateScore();
        string outcome;

        cout << "\n--- Final Results ---\n";
        cout << human->getName() << ": " << humanScore << " | Computer Bot: " << compScore << "\n";

        if (compScore > 21) {
            outcome = "Computer Bot Busted (" + to_string(compScore) + "). Winner: " + human->getName();
        } else if (humanScore > compScore) {
            outcome = human->getName() + " Wins (" + to_string(humanScore) + " vs " + to_string(compScore) + ")";
        } else if (compScore > humanScore) {
            outcome = "Computer Bot Wins (" + to_string(compScore) + " vs " + to_string(humanScore) + ")";
        } else {
            outcome = "Draw (" + to_string(humanScore) + " vs " + to_string(compScore) + ")";
        }

        cout << ">>> " << outcome << " <<<\n";
        logResultToFile(outcome);
    }

    void showSavedHistory() const {
        ifstream inFile(logFileName);
        cout << "\n--- Saved Match History (" << logFileName << ") ---\n";
        if (!inFile.is_open()) {
            cout << "No match history found yet.\n";
            return;
        }
        string line;
        while (getline(inFile, line)) {
            cout << line << endl;
        }
        inFile.close();
    }
};

// ============================================================================
// Main Function
// ============================================================================
int main() {
    cout << "=== C++ OOP Capstone: Blackjack Card Game Engine ===\n";
    cout << "Enter your name: ";
    string playerName;
    getline(cin, playerName);
    if (playerName.empty()) playerName = "Player 1";

    GameEngine game(playerName);

    while (true) {
        game.playRound();

        while (true) {
            try {
                cout << "\nPlay another round? (y = yes, n = no, h = view history): ";
                string choice;
                cin >> choice;

                if (choice == "h" || choice == "H") {
                    game.showSavedHistory();
                } else if (choice == "y" || choice == "Y") {
                    break;
                } else if (choice == "n" || choice == "N") {
                    cout << "Thanks for playing! Results saved in 'game_history.txt'.\n";
                    return 0;
                } else {
                    throw invalid_argument("Invalid option! Type 'y', 'n', or 'h'.");
                }
            } catch (const invalid_argument& e) {
                cout << "[Error] " << e.what() << endl;
            }
        }
    }

    return 0;
}