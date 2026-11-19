#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <cstdlib>
using namespace std;

/* Exercise: Falling Sand (a tiny physics simulation)

    This exercise combines classes, inheritance, virtual functions and composition.

    The idea: the world is a 2D grid. Every cell holds exactly one material: sand, water, stone...
    and also "empty space", which is simply a material called Air.
    Every tick, each material looks at the grid and says where it would like to move.
    The World then does the actual moving. The simulation runs until nothing moves anymore.

    Coordinates: grid[x][y]. x grows to the right, y grows DOWNWARDS (y = 0 is the TOP row).
    So "down" is dy = +1 and "up" is dy = -1. Everywhere in this exercise (Move, update(),
    grid, placements) the order is x first, then y.

    ------------------------------------------------------------------------------------
    PROVIDED (do not change):
        - WIDTH and HEIGHT: the size of the world
        - struct Move { int dx; int dy; };   a RELATIVE move. {0, 0} means "stay where I am".
        - Grid: a 2D array of Material pointers: Material*[WIDTH][HEIGHT]
        - everything below the "Do not touch" line: main(), reading the arguments, creating
          materials by name, clearing the screen, and the loop that calls world.tick() until the
          world has settled.

    YOU WRITE (in the marked area): Material, Air, Stone, Sand, Water and World,
    plus any helper functions you like. What each of them needs:

    class Material (abstract)
        - private variables: float density, char visual
        - public constructor:  Material(float density, char visual)
        - virtual destructor
        - public getters:  float getDensity() const
                           char  getVisual() const
        - pure virtual:    virtual Move update(const Grid& grid, int x, int y, int tick) const = 0;
              grid: the ENTIRE world. You may only look at it. Never change it.
              x, y: the position of this material (so grid[x][y] is this very object)
              tick: how many ticks have passed so far (the first tick is 0)
              returns: the move this material wants to make.

    classes Air, Stone, Sand, Water (all derived from Material)
        Each has a public constructor WITHOUT arguments that passes its constants to Material:

              class    density   visual
              Air        0.1      '.'
              Water      1.0      '~'
              Sand       1.6      'S'
              Stone      5.0      '#'

        A material can only move into a cell that holds a LIGHTER material (lower density).
        That is the only rule about density. Stone is simply so heavy that nothing can push it away.
        All materials are treated equally by the World: Air and Stone are ordinary materials whose
        update() simply returns {0, 0}.

    Tie-breaking: there is NO randomness, so that the output is always identical.
        Whenever a material has to choose between left and right, it has a "preferred side":
              left  (-1)  if (x + tick) is even
              right (+1)  if (x + tick) is odd
        (x is the material's own x position.)
        Tip: write a small helper function for this, you will need it more than once.
        Tip: another helper, "can the material at (x, y) move into (tx, ty)?" (inside the grid AND
        the target is lighter) will make Sand and Water much shorter.

    Sand: update() tries the following, in this order, and returns the first one that works:
          1. straight down:                (0, +1)
          2. down diagonally, preferred side:   (d, +1)
          3. down diagonally, the other side:  (-d, +1)
          4. otherwise: {0, 0}
        A move "works" if the target cell is inside the grid and holds a lighter material.
        Diagonal moves do not care what is in the cells directly beside the sand.
        Tip: sand sinks through water, and water gets pushed up. Same rules, nothing special!

    Water: starts the same way as sand (steps 1-3 above). If none of them work, the water
        tries to flatten out:
          4. Look LEFT along the row of the water: for n = 1, 2, 3, ...
                - the cell (x - n, y) must be inside the grid and hold a lighter material.
                  If it does not, stop looking (it is a wall, the edge, or another liquid).
                - if the cell below it, (x - n, y + 1), also holds a lighter material, that is a
                  "drop" at distance n. Stop looking.
             Then do the same looking RIGHT.
          5. If a drop was found, move ONE step towards the nearest drop: {-1, 0} or {+1, 0}.
             If both drops are equally far away, go to the preferred side.
             If there was no drop at all, return {0, 0}.
        Moving only one step per tick makes the water visibly flow.
        Tip: a helper function "distance to drop in direction dir" is a good idea.

    class World: holds the grid and runs the simulation (composition: the World HAS materials).
          - public constructor World()
                fills EVERY cell of the grid with a new Air object.
          - destructor: deletes every material in the grid. No memory leaks!
          - void place(Material* material, int x, int y)
                puts the material into the cell and takes OWNERSHIP of it (delete whatever was
                there before). If (x, y) is outside the grid, just delete 'material' and do nothing.
          - bool tick()
                advances the simulation by one step and returns true if anything moved
                (false means the world has settled and nothing will ever move again):
                  * make a "moved" flag for every cell, all false.
                  * for y from the BOTTOM row up to the top row:
                      for x from 0 to WIDTH-1:
                          - if moved[x][y] is true, skip this cell.
                          - ask grid[x][y]->update(grid, x, y, tickCount) for a Move.
                          - the move is ignored if it is {0,0}, if the target cell is outside the
                            grid, or if the target cell is already flagged as moved.
                          - otherwise SWAP the two pointers in the grid, and flag both cells as moved.
                  * afterwards increase tickCount (it starts at 0).
                This way every material moves at most once per tick (otherwise sand would fall
                several rows in one tick!). The World never asks what kind of material it is.
                It only calls update().
          - void draw() const
                prints the grid: one line per row (top row, y = 0, first), the characters of
                getVisual() with nothing in between, and '\n' at the end of each line.
                No extra spaces or empty lines.

    Do not use randomness, and do not use dynamic_cast / typeid or similar to check material types.

    ------------------------------------------------------------------------------------
    How the program is run:
        program  followed by any number of placements of 5 values each:
                <Material> <x> <y> <w> <h>    fills a w*h rectangle with that material,
                                              starting at the top-left corner (x, y).
        Later placements overwrite earlier ones. Material is one of: Air, Sand, Water, Stone.
        The program ticks until nothing moves anymore and prints ONLY the final frame.

        Example:   program Sand 2 0 1 1 Stone 0 13 24 1
        (a stone floor at the bottom and one sand grain at the top)

        If you run it WITHOUT arguments, a demo scene is run as an animation (so you can watch it).
        evaluate.py runs the tests. PROGRAM_ARGS are the arguments, EXPECTED_OUTPUTS the final frames.

    There is no need to edit compile.bat for this exercise.
*/

// Provided: do not change
const int WIDTH  = 24;
const int HEIGHT = 14;
struct Move { int dx; int dy; };
class Material;
using Grid = Material*[WIDTH][HEIGHT];

////////////////////////////////////////////////////
// Write your code here

class Material {
private:
    float density;
    char visual;

public:
    Material(float density, char visual) : density(density), visual(visual) {}
    virtual ~Material() {}

    float getDensity() const { return density; }
    char getVisual() const { return visual; }

    virtual Move update(const Grid& grid, int x, int y, int tick) const = 0;
};

inline int getPreferredSide(int x, int tick) {
    return ((x + tick) % 2 == 0) ? -1 : 1;
}

inline bool canMoveTo(const Grid& grid, int tx, int ty, float myDensity) {
    if (tx < 0 || tx >= WIDTH || ty < 0 || ty >= HEIGHT) return false;
    return grid[tx][ty]->getDensity() < myDensity;
}

inline int findDropDistance(const Grid& grid, int x, int y, int dir, float myDensity) {
    for (int n = 1; ; n++) {
        int cx = x + dir * n;
        int cy = y;
        if (!canMoveTo(grid, cx, cy, myDensity)) {
            return -1;
        }
        if (canMoveTo(grid, cx, cy + 1, myDensity)) {
            return n;
        }
    }
}

class Air : public Material {
public:
    Air() : Material(0.1f, '.') {}

    Move update(const Grid& grid, int x, int y, int tick) const override {
        return {0, 0};
    }
};

class Stone : public Material {
public:
    Stone() : Material(5.0f, '#') {}

    Move update(const Grid& grid, int x, int y, int tick) const override {
        return {0, 0};
    }
};

class Sand : public Material {
public:
    Sand() : Material(1.6f, 'S') {}

    Move update(const Grid& grid, int x, int y, int tick) const override {
        // 1. straight down: (0, +1)
        if (canMoveTo(grid, x, y + 1, getDensity())) {
            return {0, 1};
        }
        // 2. down diagonally, preferred side: (d, +1)
        int d = getPreferredSide(x, tick);
        if (canMoveTo(grid, x + d, y + 1, getDensity())) {
            return {d, 1};
        }
        // 3. down diagonally, the other side: (-d, +1)
        if (canMoveTo(grid, x - d, y + 1, getDensity())) {
            return {-d, 1};
        }
        // 4. otherwise: {0, 0}
        return {0, 0};
    }
};

class Water : public Material {
public:
    Water() : Material(1.0f, '~') {}

    Move update(const Grid& grid, int x, int y, int tick) const override {
        // 1. straight down: (0, +1)
        if (canMoveTo(grid, x, y + 1, getDensity())) {
            return {0, 1};
        }
        // 2. down diagonally, preferred side: (d, +1)
        int d = getPreferredSide(x, tick);
        if (canMoveTo(grid, x + d, y + 1, getDensity())) {
            return {d, 1};
        }
        // 3. down diagonally, the other side: (-d, +1)
        if (canMoveTo(grid, x - d, y + 1, getDensity())) {
            return {-d, 1};
        }

        // 4. Flatten out: look LEFT and RIGHT for nearest drop
        int leftDrop = findDropDistance(grid, x, y, -1, getDensity());
        int rightDrop = findDropDistance(grid, x, y, 1, getDensity());

        // 5. Move towards the nearest drop
        if (leftDrop == -1 && rightDrop == -1) {
            return {0, 0};
        }
        if (leftDrop != -1 && (rightDrop == -1 || leftDrop < rightDrop)) {
            return {-1, 0};
        }
        if (rightDrop != -1 && (leftDrop == -1 || rightDrop < leftDrop)) {
            return {1, 0};
        }
        // If both drops are equally far away, go to the preferred side
        return {d, 0};
    }
};

class World {
private:
    Grid grid;
    int tickCount;

public:
    World() : tickCount(0) {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                grid[x][y] = new Air();
            }
        }
    }

    ~World() {
        for (int x = 0; x < WIDTH; x++) {
            for (int y = 0; y < HEIGHT; y++) {
                delete grid[x][y];
            }
        }
    }

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    void place(Material* material, int x, int y) {
        if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
            delete material;
            return;
        }
        delete grid[x][y];
        grid[x][y] = material;
    }

    bool tick() {
        bool moved[WIDTH][HEIGHT] = {};
        bool anythingMoved = false;

        for (int y = HEIGHT - 1; y >= 0; y--) {
            for (int x = 0; x < WIDTH; x++) {
                if (moved[x][y]) continue;

                Move m = grid[x][y]->update(grid, x, y, tickCount);

                if (m.dx == 0 && m.dy == 0) continue;

                int tx = x + m.dx;
                int ty = y + m.dy;

                if (tx < 0 || tx >= WIDTH || ty < 0 || ty >= HEIGHT) continue;
                if (moved[tx][ty]) continue;

                Material* temp = grid[x][y];
                grid[x][y] = grid[tx][ty];
                grid[tx][ty] = temp;

                moved[x][y] = true;
                moved[tx][ty] = true;
                anythingMoved = true;
            }
        }

        tickCount++;
        return anythingMoved;
    }

    void draw() const {
        for (int y = 0; y < HEIGHT; y++) {
            for (int x = 0; x < WIDTH; x++) {
                cout << grid[x][y]->getVisual();
            }
            cout << '\n';
        }
    }
};

Material* materialFromName(const string& type)
{
    if (type == "Air")   return new Air();
    if (type == "Sand")  return new Sand();
    if (type == "Water") return new Water();
    if (type == "Stone") return new Stone();
    return nullptr;
}

// Clears the terminal so that frames are drawn on top of each other.
// Windows (cmd / PowerShell) has the "cls" command. Linux and macOS terminals
// understand the ANSI escape codes: "clear screen" followed by "cursor to top-left".
void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H" << flush;
#endif
}

// Waits a little (a busy-wait is ugly, but works with every compiler without extra libraries).
void waitMilliseconds(int ms)
{
    auto end = chrono::steady_clock::now() + chrono::milliseconds(ms);
    while (chrono::steady_clock::now() < end) { }
}

int main(int argc, char* argv[]) {
    vector<string> args(argv + 1, argv + argc);

    // No arguments: run a demo scene as an animation.
    bool animate = args.empty();
    if (animate) {
        // Scene 1: sand lands on a shelf and piles up, water lands on the floor next to a wall
        args = { "Stone", "0", "13", "24", "1", "Stone", "3", "7", "9", "1", "Stone", "18", "9", "1", "4", "Sand", "4", "0", "6", "3", "Water", "14", "0", "3", "3" };
 
        // Scene 2: water runs off the edge of a shelf
        // args = { "Stone", "8", "9", "8", "1", "Water", "11", "8", "3", "1" };
 
        // Scene 3: water fills a basin and levels out
        // args = { "Stone", "0", "13", "24", "1", "Stone", "6", "8", "1", "5", "Stone", "17", "8", "1", "5", "Water", "7", "0", "10", "2" };
 
        // Scene 4: sand sinks through the water in a bowl
        // args = { "Stone", "0", "13", "24", "1", "Stone", "8", "9", "1", "4", "Stone", "15", "9", "1", "4", "Water", "9", "11", "6", "2", "Sand", "11", "0", "2", "2" };
 
        // Scene 5: sand and water swap places
        // args = { "Sand", "0", "0", "24", "3", "Water", "0", "3", "24", "3" };
    }

    World world;

    for (size_t i = 0; i + 4 < args.size(); i += 5) {
        string type = args[i];
        int x = stoi(args[i + 1]);
        int y = stoi(args[i + 2]);
        int w = stoi(args[i + 3]);
        int h = stoi(args[i + 4]);

        for (int cy = y; cy < y + h; cy++) {
            for (int cx = x; cx < x + w; cx++) {
                Material* material = materialFromName(type);
                if (material == nullptr) {
                    cout << "unknown material: " << type << endl;
                    return 0;
                }
                world.place(material, cx, cy);
            }
        }
    }

    if (animate) {
        clearScreen();
        world.draw();
        waitMilliseconds(300);
    }

    // Safety net: if a buggy material keeps moving forever, stop after MAX_TICKS.
    const int MAX_TICKS = 10000;
    for (int ticks = 0; ticks < MAX_TICKS && world.tick(); ticks++) {
        if (animate) {
            clearScreen();
            world.draw();
            waitMilliseconds(80);
        }
    }

    if (!animate)
        world.draw();

    return 0;
}