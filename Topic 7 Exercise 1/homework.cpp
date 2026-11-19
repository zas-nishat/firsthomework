#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// ---------------------------------------------------------------------------
// EXERCISE: a PRIORITY QUEUE built with templates
//
// Write a class template PriorityQueue<T> that stores items of type T, each
// together with an int priority. The item with the HIGHEST priority number
// is the first one to leave the queue.
//
//   void push(const T& item, int priority)
//        Add an item with its priority.
//
//   bool pop(T& out)
//        Remove the item with the highest priority and give it back through
//        'out'. Return false (and leave 'out' alone) if the queue is empty.
//
//   int size() const
//        How many items are currently stored.
//
// Rules:
//   - Use std::vector (already included) for storage.
//   - Your class must work for any type T, so don't compare the items themselves, only the priorities.
//   - If two items have the same priority, either may leave first.
//   - Don't touch anything outside the marked area.
// ---------------------------------------------------------------------------

// ======================= YOUR CODE STARTS HERE =============================

template <typename T>
class PriorityQueue {
private:
    struct Entry {
        T item;
        int priority;
    };

    vector<Entry> items;

public:
    void push(const T& item, int priority) {
        items.push_back({item, priority});
    }

    bool pop(T& out) {
        if (items.empty()) {
            return false;
        }

        int highest = 0;

        for (int i = 1; i < items.size(); i++) {
            if (items[i].priority > items[highest].priority) {
                highest = i;
            }
        }

        out = items[highest].item;
        items.erase(items.begin() + highest);
        return true;
    }

    int size() const {
        return items.size();
    }
};



// ======================== YOUR CODE ENDS HERE ==============================


// ---------------------------------------------------------------------------
// Test driver (do not modify).
// ---------------------------------------------------------------------------
template <typename T>
void runCommands(const vector<string>& args, size_t i) {
    PriorityQueue<T> q;
    while (i < args.size()) {
        string cmd = args[i++];
        if (cmd == "push" && i + 1 < args.size()) {
            T value;
            istringstream(args[i++]) >> value;
            int priority = stoi(args[i++]);
            q.push(value, priority);
        } else if (cmd == "pop") {
            T value;
            if (q.pop(value)) cout << value << " ";
            else              cout << "empty ";
        } else {
            cout << "bad command: " << cmd << " ";
        }
    }
    cout << "size: " << q.size() << endl;
}

int main(int argc, char* argv[]) {
    vector<string> args(argv + 1, argv + argc);
    if (args.empty())
        args = {"string", "push", "email", "2", "push", "report", "5", "push", "call", "3", "pop", "pop"};
        // by default output should be "report call size: 1"

    string type = args[0];
    if      (type == "int")    runCommands<int>(args, 1);
    else if (type == "string") runCommands<string>(args, 1);
    else { cout << "unknown type: " << type << endl; return 1; }
    return 0;
}