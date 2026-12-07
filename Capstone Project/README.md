# C++ OOP Capstone Project: Blackjack Card Game Engine

**Author:** Zahed Al Sabit

A console-based **Blackjack Card Game Engine** implemented in C++ demonstrating core Object-Oriented Programming (OOP) principles. A human player competes against a rule-based computer dealer, with match outcomes automatically logged to an external text file (`game_history.txt`).

---

## Project Structure

```text
├── main.cpp           # Complete C++ source code with OOP annotations
├── Zahed_sabit.exe    # Compiled Windows executable (generated after compilation)
├── game_history.txt   # Auto-generated match history log (created after Round 1)
└── README.md          # Build, execution, and gameplay documentation
```

---

## Step-by-Step Build & Execution Guide

### Prerequisites

- A C++ compiler supporting **C++17** or newer (`g++`, `clang++`, or MSVC).

### Step 1: Open Terminal in the Project Folder

Navigate to the directory containing `main.cpp` (or open VS Code Terminal using `Ctrl + ~`):

```bash
cd path/to/your/folder
```

### Step 2: Compile the Source Code

Run the compiler command below to generate the executable file:

- **Windows:**
  ```cmd
  g++ -std=c++17 -Wall -Wextra main.cpp -o Zahed_sabit.exe
  ```
- **macOS:**
  ```bash
  clang++ -std=c++17 -Wall -Wextra main.cpp -o Zahed_sabit
  ```

### Step 3: Run the Executable

Execute the compiled program from the terminal:

- **Windows:**
  ```cmd
  .\Zahed_sabit.exe
  ```
  _(Alternatively, double-click `Zahed_sabit.exe` directly inside File Explorer.)_
- **macOS:**
  ```bash
  ./Zahed_sabit
  ```

---

## Step-by-Step Gameplay & Input Instructions

Once the executable starts, follow the on-screen prompts in the terminal:

1. **Enter Player Name:**
   - When prompted with `Enter your name:`, type your name (e.g., `Zahed`) and press `Enter`.
2. **Initial Deal & Your Turn:**
   - Two cards are dealt to you and two to the Computer Bot (one of the bot's cards remains hidden).
   - When prompted with `do you want to Hit (h) or Stand (s)?`:
     - Type `h` and press `Enter` to **Hit** (draw another card to get closer to 21).
     - Type `s` and press `Enter` to **Stand** (keep your current score and end your turn).
   - _(If your score exceeds 21, you bust and the Computer Bot wins the round.)_
3. **Computer Turn & Automatic `.txt` Log Creation:**
   - After you stand, the Computer Bot automatically plays its turn (hitting while its score is under 17).
   - The round winner is displayed on screen, and **`game_history.txt` is automatically created** (or updated) in the same directory with the round's result.
4. **Post-Round Menu:**
   - When prompted with `Play another round? (y = yes, n = no, h = view history):`:
     - Type `y` and press `Enter` to start a new round.
     - Type `h` and press `Enter` to read and display all saved results from `game_history.txt`.
     - Type `n` and press `Enter` to exit the program.

---

## OOP Elements Implemented

1. **Class Composition (`Deck`, `Player`, `GameEngine`):**
   - `Deck` contains a collection of `Card` objects (`std::vector<Card>`).
   - `Player` owns a hand of `Card` objects.
   - `GameEngine` composes a `Deck` and manages `Player` instances.
2. **Inheritance (`Player` -> `HumanPlayer`, `ComputerPlayer`):**
   - `HumanPlayer` and `ComputerPlayer` inherit shared attributes (`name`, `hand`) and scoring logic from the abstract base class `Player`.
3. **Dynamic Polymorphism (`virtual bool wantsToHit() = 0`):**
   - `GameEngine` interacts with players via `Player*` pointers, resolving `wantsToHit()` at runtime based on whether the player is human or computer.
4. **Static Polymorphism (Operator Overloading):**
   - Overloaded `operator<<` in `Card` to format and print card details cleanly to output streams.
5. **Templates (`displayCollection<T>`):**
   - Generic template function used to print any `std::vector<T>` collection cleanly.
6. **Exception Management (`try / catch` with `std::invalid_argument` & `std::runtime_error`):**
   - Gracefully handles invalid keyboard inputs and empty-deck conditions without crashing.
7. **STL Containers & Algorithms (`std::vector`, `std::shuffle`, `std::mt19937`):**
   - Stores cards in `std::vector` and shuffles the deck using `std::shuffle`.
8. **External File Streams (`std::ofstream`, `std::ifstream`):**
   - Automatically creates/appends round results to `game_history.txt` and reads saved match history back into the console.
