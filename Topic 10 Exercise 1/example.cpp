#include <iostream>
#include <iomanip>
#include <string>
#include <stack>
#include <cctype>
using namespace std;

/* Demo: a tiny text editor with undo / redo (the "command pattern").

    Every action the user can do is an object (a Command) that knows how to
    do itself (execute) and how to take itself back (undo). The editor just keeps
    the executed commands on a stack: undoing means taking the top one and calling
    its undo(). A second stack remembers the undone ones, so they can be redone.
*/

// ---------- commands ----------

class Command {
public:
    // The destructor MUST be virtual. The editor deletes commands through a Command*,
    // and without 'virtual' only the base part would be destroyed (members of the
    // derived class, e.g. the strings below, would leak).
    virtual ~Command() { }
    virtual void execute(string& doc) = 0;
    virtual void undo(string& doc) = 0;
};

// Adds text at the end of the document.
class CommandAppend : public Command {
    string text;
public:
    CommandAppend(const string& text) : text(text) { }
    void execute(string& doc) override { doc += text; }
    void undo(string& doc) override { doc.erase(doc.size() - text.size()); }
};

// Deletes the last 'count' characters.
class CommandDeleteLast : public Command {
    size_t count;   // size_t is the unsigned integer type the standard library uses for sizes and positions
    string removed; // filled in by execute(), because undo() needs it to put the text back
public:
    CommandDeleteLast(size_t count) : count(count) { }
    void undo(string& doc) override { doc += removed; }
    void execute(string& doc) override {
        size_t n = count < doc.size() ? count : doc.size();   // can't delete more than there is
        removed = doc.substr(doc.size() - n);                 // remember what we are about to lose
        doc.erase(doc.size() - n);
    }
};

// Turns the whole document into upper case.
class CommandUppercase : public Command {
    string before;   // we can't "un-uppercase" a text, so we keep a copy of the old one
public:
    void undo(string& doc) override { doc = before; }
    void execute(string& doc) override {
        before = doc;
        for (char& c : doc) c = toupper(c);
    }
};

// ---------- editor ----------

class Editor {
public:
    string doc;

    // The two stacks own the commands: whatever pointer is in one of them
    // must be deleted exactly once, by us.
    stack<Command*> undoStack;   // commands that were executed (the last one is on top)
    stack<Command*> redoStack;   // commands that were undone (the last undone is on top)

    // std::stack is a "container adapter": it wraps another container (a deque by
    // default) and deliberately only exposes push, pop and top, so it can only be
    // used in a last-in-first-out way. That is why it has no iterators and no
    // range-for loop. To delete everything we pop one by one.
    static void clear(stack<Command*>& s) {
        while (!s.empty()) {
            delete s.top();      // delete the command...
            s.pop();             // ...then remove the (now dangling) pointer from the stack
        }
    }


    Editor() { }
    ~Editor() { clear(undoStack); clear(redoStack); }

    // We have a destructor that deletes the pointers, so a copy of an Editor would
    // hold the SAME pointers and both editors would delete them (double delete).
    // Simplest fix: forbid copying. 'delete' makes any attempt a compile error.
    Editor(const Editor&) = delete;
    Editor& operator=(const Editor&) = delete;

    // Executes a command and remembers it. The editor takes ownership of 'cmd'.
    // Usage:  editor.run(new CommandAppend("hi"));
    void run(Command* cmd) {
        cmd->execute(doc);
        undoStack.push(cmd);
        clear(redoStack);        // a new action makes the old "redo" history invalid
    }

    void undo() {
        if (undoStack.empty()) return;
        Command* cmd = undoStack.top();
        undoStack.pop();
        cmd->undo(doc);
        redoStack.push(cmd);     // not deleted: we may still want to redo it
    }

    void redo() {
        if (redoStack.empty()) return;
        Command* cmd = redoStack.top();
        redoStack.pop();
        cmd->execute(doc);
        undoStack.push(cmd);
    }
};

// ---------- demo ----------

size_t readNumber() { size_t n = 0; cin >> n; return n; }
string readText()   { string s;     cin >> quoted(s); return s; }

int main() {
    Editor editor;
    string cmd;

    while (true) {
        // Redraw: "\033[2J\033[H" is an ANSI escape code (clear screen, cursor to top left).
        cout << "\033[2J\033[H\n\nCommands:\nadd \"<string>\"\nupper\ndelete <int>\nundo\nredo\nexit\n\n---------- FILE ----------\n\n"
             << editor.doc
             << "\n\n-------- END FILE --------\n\n> ";

        if (!(cin >> cmd) || cmd == "exit") break;
        if (cmd == "add")                   editor.run(new CommandAppend(readText()));
        else if (cmd == "upper")            editor.run(new CommandUppercase());
        else if (cmd == "delete")           editor.run(new CommandDeleteLast(readNumber()));
        else if (cmd == "undo")             editor.undo();
        else if (cmd == "redo")             editor.redo();
    }

    return 0;   // ~Editor deletes every command that is still on a stack
}