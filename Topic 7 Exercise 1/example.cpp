#include <iostream>   // cout, endl
#include <cmath>      // sqrt
using namespace std;  // lets us write cout instead of std::cout

// ---------------------------------------------------------------------------
// TEMPLATE DECLARATION
// Everything in <...> is a template parameter. The compiler fills them in when
// we write Cache<...> in main(), and generates a separate class for each
// combination we use.
//
//   typename Key      -> a TYPE parameter: the type of the lookup keys
//   typename Value    -> a TYPE parameter: the type of the stored results
//   int capacity      -> a VALUE parameter: a number fixed at compile time
//                        (needed because we use it as an array size below)
//   Value (*compute)(Key)
//                     -> a VALUE parameter that is a FUNCTION POINTER.
//                        Read it as: "compute is a pointer to a function that
//                        takes a Key and returns a Value".
// ---------------------------------------------------------------------------
template <typename Key, typename Value, int capacity, Value (*compute)(Key)>
class Cache {
private:
    // Two parallel arrays: keys[i] and values[i] belong together.
    // Their types and size come from the template parameters.
    Key   keys[capacity];
    Value values[capacity];

    // How many slots are currently in use (also the index of the next free slot).
    int   count = 0;

public:
    // Returns the value for 'key'. Uses the cached one if we have it,
    // otherwise calls compute(key) to produce it.
    // 'const Key&' = pass by reference (no copy), and we promise not to change it.
    Value getOrExecute(const Key& key) {

        // Step 1: look through the stored keys (only the first 'count' slots are filled).
        for (int i = 0; i < count; i++) {
            if (keys[i] == key) {   // needs Key to support ==
                cout << "[ found " << values[i] << " derived from key "<< key << " at index " << i << " - no execution required! ]" << endl;
                return values[i];   // cache hit: return early, compute() is never called
            }
        }

        // Step 2: cache miss, so do the real work by calling the function
        // that was passed in as a template parameter.
        Value value = compute(key);
        cout << "[ computed " << value << " from " << key << " ]" << endl;

        // Step 3: remember the result, but only if there is space left.
        // (This cache never evicts: once full, new results are not stored.)
        if (count < capacity) {
            cout << "  [ saved " << value << " derived from " << key << " at index " << count << " ]" << endl;
            keys[count] = key;      // store at the first free slot...
            values[count] = value;
            ++count;                // ...then move the free-slot index forward
        }
        else cout << "  [ cache full, can't save ]" << endl;
        return value;
    }
};

// Two ordinary functions. Each one matches the shape Value (*)(Key) that the
// template expects: the parameter type is the Key, the return type is the Value.
int squareInt(int a) { return a * a; }          // Key = int,   Value = int
float sqrtFloat(float a) { return sqrt(a); }    // Key = float, Value = float

int main() {
    // Instantiate the template: Key = int, Value = int, capacity = 5,
    // compute = squareInt. Passing the function name (no parentheses, no
    // call) gives the template a pointer to it.
    Cache<int, int, 5, squareInt> intSquareCache;

    // Range-based for loop: 'number' takes each value from the list in turn.
    // Repeated numbers show cache hits; numbers after the cache fills up show "can't save".
    for (int number : {5, 5, 2, 9, 6, 6, 5, 2, 2, 3, 6, 11, 11, 9})
        intSquareCache.getOrExecute(number);

    cout << "\nNew Cache\n" << endl;

    // Same class template, different arguments: this is a completely separate
    // class from the one above, with float keys/values, 3 slots, and sqrtFloat.
    Cache<float, float, 3, sqrtFloat> floatSqrtCache;
    for (float number : {5, 5, 2, 9, 6})
        floatSqrtCache.getOrExecute(number);

    return 0;
}