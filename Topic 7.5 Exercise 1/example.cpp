#include <iostream>
using namespace std;

// A struct is the same as a class, but its members are public by default.
// Commonly used for small bundles of plain data.

// the class version needs "public:"
class PointClass {
public:
    int x, y;
};

// the struct version doesn't
struct PointStruct { int x, y; };

// a function can return a whole struct (this is what Move is used for in the exercise)
PointStruct moveRight(PointStruct p) {
    return {p.x + 1, p.y};
}

int main() {
    // curly braces fill in the members in order (works for both, as long as all members are public)
    PointClass pClass = {5, 8};
    PointStruct pStruct = {5, 8};

    // usage is identical
    cout << pClass.x + pClass.y << endl;
    cout << pStruct.x + pStruct.y << endl;

    PointStruct moved = moveRight(pStruct);
    cout << moved.x << " " << moved.y << endl;

    return 0;
}