#include <iostream>
#include <string>
#include <stdexcept>   // invalid_argument and the other standard exception classes
#include <cmath>       // sqrt
using namespace std;

// ---------------------------------------------------------------------------
// Part 1: a custom exception hierarchy
//
// Exceptions are ordinary classes. Inheriting from a standard exception class
// (here invalid_argument, which itself derives from std::exception) gives us
// the what() method for free and lets generic code catch our errors as
// "const exception&".
//
// The hierarchy is:
//
//     std::exception
//       └─ std::invalid_argument
//            └─ TriangleError
//                 ├─ SideLengthError
//                 └─ InequalityError
//
// A catch for a base class also catches every class derived from it, so a
// caller can choose how precise to be: catch SideLengthError to handle only
// that problem, or catch TriangleError to handle "any triangle problem" with
// a single catch.
// ---------------------------------------------------------------------------

// Base class for all triangle-related errors. It adds nothing of its own; its
// job is to group the more specific errors under one name.
struct TriangleError : public invalid_argument {
    // Pass the message up to invalid_argument, which stores it for what().
    TriangleError(const string& message) : invalid_argument(message) { }
};

struct SideLengthError : public TriangleError {     // a side is zero or negative
    SideLengthError(const string& message) : TriangleError(message) { }
};

struct InequalityError : public TriangleError {     // positive sides, but they can't close up
    InequalityError(const string& message) : TriangleError(message) { }
};

// ---------------------------------------------------------------------------
// Part 2: throwing from a constructor
//
// A constructor cannot return an error code, so throwing is the natural way
// to report that the arguments are unusable. If a constructor throws, the
// object is never created, so no one can ever hold an invalid Triangle.
// ---------------------------------------------------------------------------
class Triangle {
    double edgeA, edgeB, edgeC;
public:
    Triangle(double edgeA, double edgeB, double edgeC) : edgeA(edgeA), edgeB(edgeB), edgeC(edgeC) {
        // Check 1: every side must be positive.
        // "throw" immediately leaves the constructor; the lines below do not run.
        if (edgeA <= 0 || edgeB <= 0 || edgeC <= 0)
            throw SideLengthError("sides must be positive");

        // Check 2: the triangle inequality. Each side must be shorter than the
        // sum of the other two. We use <= so that "flat" triangles such as
        // (1, 2, 3), where the sides just barely fail to close up, are rejected too.
        // This check is only reached when all sides are positive.
        if (edgeA + edgeB <= edgeC || edgeA + edgeC <= edgeB || edgeB + edgeC <= edgeA)
            throw InequalityError("these sides do not form a triangle");
    }

    // No checks needed here: a Triangle that exists is always a valid one,
    // because the constructor would have thrown otherwise. Validating once, at
    // construction, keeps every other member function simple.
    double perimeter() const { return edgeA + edgeB + edgeC; }

    // Heron's formula: area from the three side lengths. The square root is
    // safe because validation guarantees the expression under it is positive.
    double area() const {
        double semiPerimeter = perimeter() / 2;
        return sqrt(semiPerimeter * (semiPerimeter - edgeA) * (semiPerimeter - edgeB) * (semiPerimeter - edgeC));
    }
};

int main() {
    // -----------------------------------------------------------------------
    // Part 3: using our own exceptions
    //
    // Three test cases, one for each outcome:
    //   {3, 4, 5}   valid triangle
    //   {-1, 2, 2}  negative side          -> SideLengthError
    //   {1, 2, 10}  1 + 2 is not > 10      -> InequalityError
    // -----------------------------------------------------------------------
    double triangleSides[][3] = { {3, 4, 5}, {-1, 2, 2}, {1, 2, 10} };

    // Each element of triangleSides is a row of 3 doubles. "auto&" binds sides
    // to the row itself (no copy), so sides[0], sides[1], sides[2] are its values.
    for (auto& sides : triangleSides) {
        try {
            // If the constructor throws, t is never created and the next two
            // lines (the output) are skipped. Control goes to a catch block.
            // If it succeeds, t is valid and no checking is needed afterwards.
            Triangle t(sides[0], sides[1], sides[2]);
            cout << sides[0] << ", " << sides[1] << ", " << sides[2]
                 << " -> perimeter " << t.perimeter() << ", area " << t.area() << endl;
        }
        // Catch order matters: the catch blocks are tried from top to bottom and
        // the FIRST one that matches is used; the others are skipped.
        // Because a derived-class exception also matches a catch for its base
        // class, the specific types must come first and the base class last.
        // If TriangleError were listed first, it would match every triangle
        // exception and the two catches below it could never run.
        catch (const SideLengthError& e) { cout << sides[0] << ", " << sides[1] << ", " << sides[2] << " -> bad length: " << e.what() << endl; }
        catch (const InequalityError& e) { cout << sides[0] << ", " << sides[1] << ", " << sides[2] << " -> no triangle: "  << e.what() << endl; }
        // Fallback for any other TriangleError. Nothing in this program throws
        // a plain TriangleError, so this branch never runs here. It would catch
        // any new TriangleError subclass added later that has no catch of its own.
        catch (const TriangleError& e)   { cout << sides[0] << ", " << sides[1] << ", " << sides[2] << " -> triangle error: " << e.what() << endl; }
    }

    // After each exception is handled, the loop simply moves on to the next
    // set of sides. One bad triangle does not stop the program.
    return 0;
}