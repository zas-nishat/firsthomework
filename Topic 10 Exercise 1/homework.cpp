#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <stdexcept>
using namespace std;

/* Exercise: Simple Bank

    This exercise combines std::map, std::vector, std::sort and exceptions.

    The idea: a small bank keeps the balance of each account in a map (id -> balance).
    All money amounts are whole numbers (int), there are no cents.

    ------------------------------------------------------------------------------------
    PROVIDED (do not change):
        - the #includes above
        - everything below the "Do not touch" line: main(), which executes bank commands
          given on the command line and prints the results or the errors.

    YOU WRITE (in the marked area): the Bank class, plus any helper functions you like.

    class Bank
        - private: a map<string, int> with the balance of every account.
        - void open(const string& id, int initial)
            Checks, in this order:
              * invalid_argument  if initial < 0:
                                    initial balance cannot be negative
              * runtime_error     if the id is already used:
                                    account '<id>' already exists
        - void deposit(const string& id, int amount)
            Checks, in this order:
              * runtime_error     if the id does not exist:
                                    no such account '<id>'
              * invalid_argument  if amount <= 0:
                                    amount must be positive
        - void withdraw(const string& id, int amount)
            The same two checks as deposit, then:
              * runtime_error     if the balance is lower than amount:
                                    insufficient funds in '<id>'
        - void transfer(const string& from, const string& to, int amount)
            Takes the money from one account and puts it on the other. Checks, in this
            order: <from> exists, <to> exists (both runtime_error, as above), then the
            amount and the funds (same errors as withdraw).
            If anything fails, NOTHING changes.
            Tip: you can reuse withdraw and deposit.
        - int balance(const string& id) const
            throws runtime_error if the id does not exist (same message as above).
        - vector<pair<string,int>> ranking() const
            all accounts as (id, balance), the richest first, equal balances ordered by id.
            Use std::sort with your own comparison function.

    Do not use anything else than the exceptions described here to report errors
    (no return codes, no printing inside the class, no exit()).

    ------------------------------------------------------------------------------------
    How the program is run:
        program                   runs a small demo
        program  <command> ...    executes the commands one after another and prints
                                  the results or the errors. The commands are:
                                      open <id> <amount>
                                      deposit <id> <amount>
                                      withdraw <id> <amount>
                                      transfer <from> <to> <amount>
                                      balance <id>
                                      ranking

        Example:   program open anna 1000 deposit anna 50 balance anna
*/

////////////////////////////////////////////////////
// your code goes here

bool compareAccounts(const pair<string, int>& a, const pair<string, int>& b) {
    if (a.second != b.second) {
        return a.second > b.second; // বেশি ব্যালেন্স আগে (richest first)
    }
    return a.first < b.first;       // ব্যালেন্স সমান হলে id অনুযায়ী (alphabetical)
}

class Bank {
private:
    map<string, int> accounts;

public:
    void open(const string& id, int initial) {
        if (initial < 0) {
            throw invalid_argument("initial balance cannot be negative");
        }
        if (accounts.count(id) > 0) {
            throw runtime_error("account '" + id + "' already exists");
        }
        accounts[id] = initial;
    }

    void deposit(const string& id, int amount) {
        if (accounts.count(id) == 0) {
            throw runtime_error("no such account '" + id + "'");
        }
        if (amount <= 0) {
            throw invalid_argument("amount must be positive");
        }
        accounts[id] += amount;
    }

    void withdraw(const string& id, int amount) {
        if (accounts.count(id) == 0) {
            throw runtime_error("no such account '" + id + "'");
        }
        if (amount <= 0) {
            throw invalid_argument("amount must be positive");
        }
        if (accounts[id] < amount) {
            throw runtime_error("insufficient funds in '" + id + "'");
        }
        accounts[id] -= amount;
    }

    void transfer(const string& from, const string& to, int amount) {
        if (accounts.count(from) == 0) {
            throw runtime_error("no such account '" + from + "'");
        }
        if (accounts.count(to) == 0) {
            throw runtime_error("no such account '" + to + "'");
        }
        // withdraw প্রথমে কল করলে amount <= 0 এবং insufficient funds চেক হয়ে যাবে।
        // কোনো এরর হলে এখানেই exception থ্রো হবে এবং ব্যালেন্স অপরিবর্তিত থাকবে।
        withdraw(from, amount);
        deposit(to, amount);
    }

    int balance(const string& id) const {
        auto it = accounts.find(id);
        if (it == accounts.end()) {
            throw runtime_error("no such account '" + id + "'");
        }
        return it->second;
    }

    vector<pair<string, int>> ranking() const {
        vector<pair<string, int>> result(accounts.begin(), accounts.end());
        sort(result.begin(), result.end(), compareAccounts);
        return result;
    }
};

// your code ends here
////////////////////////////////////////////////////
// Do not touch anything below this line
////////////////////////////////////////////////////

// Executes one command and prints the result.
// Returns how many arguments the command used (0 if the command is unknown or incomplete).
size_t runCommand(Bank& bank, const vector<string>& args, size_t i)
{
    const string& name = args[i];
    size_t needed;
    if      (name == "transfer")                          needed = 4;
    else if (name == "open" || name == "deposit" || name == "withdraw") needed = 3;
    else if (name == "balance")                           needed = 2;
    else if (name == "ranking")                           needed = 1;
    else {
        cout << "unknown command " << name << "\n";
        return 0;
    }
    if (i + needed > args.size()) {
        cout << "missing argument for " << name << "\n";
        return 0;
    }

    for (size_t k = 0; k < needed; k++)
        cout << (k ? " " : "") << args[i + k];
    cout << " ->";

    try {
        if      (name == "open")     { bank.open(args[i + 1], stoi(args[i + 2])); cout << " ok"; }
        else if (name == "deposit")  { bank.deposit(args[i + 1], stoi(args[i + 2])); cout << " ok"; }
        else if (name == "withdraw") { bank.withdraw(args[i + 1], stoi(args[i + 2])); cout << " ok"; }
        else if (name == "transfer") { bank.transfer(args[i + 1], args[i + 2], stoi(args[i + 3])); cout << " ok"; }
        else if (name == "balance")  { int b = bank.balance(args[i + 1]); cout << " " << b; }
        else if (name == "ranking") {
            vector<pair<string, int>> r = bank.ranking();
            if (r.empty())
                cout << "\n  (no accounts)";
            for (size_t n = 0; n < r.size(); n++)
                cout << "\n  " << n + 1 << ". " << r[n].first << " " << r[n].second;
        }
    }
    catch (const invalid_argument& e) { cout << " [argument] " << e.what(); }
    catch (const runtime_error& e)    { cout << " [runtime] "  << e.what(); }
    catch (const exception& e)        { cout << " [unexpected] " << e.what(); }
    cout << "\n";
    return needed;
}

int main(int argc, char* argv[]) {
    vector<string> args(argv + 1, argv + argc);

    // No arguments: run a demo.
    if (args.empty()) {
        args = { "open", "anna", "100", "open", "ben", "1000",
                 "transfer", "ben", "anna", "250", "ranking" };
    }

    Bank bank;
    size_t i = 0;
    while (i < args.size()) {
        size_t used = runCommand(bank, args, i);
        if (used == 0)
            break;
        i += used;
    }

    return 0;
}