#include <iostream>
#include <string>
#include <map>
#include <fstream>
#include <stdexcept>
#include <vector>
using namespace std;

/* Exercise: Config File Parser (exceptions)

    This exercise combines classes, inheritance, std::map, file reading and exceptions.

    The idea: many programs read their settings from a text file with lines like "width = 80".
    A config file can go wrong in many ways: the file may not exist, a line may be malformed,
    a key may be missing, or a value may not be a number. Instead of returning error codes,
    your code THROWS an exception that describes exactly what went wrong, and main() decides
    what to do about it.

    ------------------------------------------------------------------------------------
    PROVIDED (do not change):
        - the #includes above
        - everything below the "Do not touch" line: main(), which loads a config file,
          calls your getters and prints what they return, or the exception they throw.

    YOU WRITE (in the marked area): the exception classes and the Config class,
    plus any helper functions you like.

    The config file format
        - One setting per line:   key = value
        - The line is split at the FIRST '='. Spaces and tabs around the key and around the
          value are ignored (also a '\r' at the end of the line, for Windows line endings).
        - Empty lines (also lines with only spaces) and lines starting with '#' are ignored.
        - The value may be empty ("name =" is a valid line, the value is "").
        - Example:
              # window settings
              name    = demo
              width   = 80
              height  = 60
              scale   = 1.5
              verbose = true

    The exception classes
        class ConfigError                     the base class of all the others
            derived from std::runtime_error
            public constructor: ConfigError(const string& message)
                (the message is what what() returns)
        classes FileError, FormatError, MissingKeyError, ValueError
            all derived from ConfigError, each with a public constructor taking a
            const string& message.

    class Config
        - private variable: a map<string, string> with all the keys and values. Every value is
          stored as a string; numbers are only converted when somebody asks for them.
        - public constructor: Config(const string& filename)
            reads the whole file, line by line (the first line is line 1, empty lines and
            comments count too), and throws:
              * FileError       if the file cannot be opened:
                                    cannot open file '<filename>'
              * FormatError     if a line (after the ignoring rules above) has no '=':
                                    line <n>: missing '='
              * FormatError     if the key in front of the '=' is empty:
                                    line <n>: empty key
              * FormatError     if the key was already defined on an earlier line:
                                    line <n>: duplicate key '<key>'
            The checks above are done in this order, and the first error ends the reading.
        - bool has(const string& key) const
            true if the key exists.
        - string getString(const string& key) const
            returns the value. Throws MissingKeyError if the key does not exist:
                                    missing key '<key>'
        - int getInt(const string& key) const
            returns the value as an int. Throws MissingKeyError if the key does not exist.
            Throws ValueError if the WHOLE value is not an integer ("12abc", "3.5", "" and
            numbers that are too big for an int are all errors):
                                    key '<key>' has invalid value '<value>'
        - double getDouble(const string& key) const
            the same, for a double ("1.5" and "2" are fine, "1.5x" is an error).
        - bool getBool(const string& key) const
            the same, for a bool. The value must be exactly "true" or "false".
        - bool getBool(const string& key, bool defaultValue) const
            returns defaultValue if the key does not exist. If it does exist, it behaves
            like getBool(key) (so it can still throw a ValueError).

        Tip: std::stoi and std::stod throw std::invalid_argument and std::out_of_range
        themselves. Those must NOT leak out of your Config class: catch them and throw
        your own ValueError instead.
        Tip: stoi and stod have an optional second parameter that tells you how many
        characters they used. That is how you find out about trailing garbage like "12abc".
        Tip: a small helper function that trims spaces, tabs and '\r' from both ends of a
        string will make the constructor much shorter.

    Do not use anything else than the exceptions described here to report errors
    (no return codes, no printing inside Config, no exit()).

    ------------------------------------------------------------------------------------
    How the program is run:
        program                   runs a small demo on config_ok.txt
        program  <config file>  <getter> <key>  ...
                                  loads the file with your Config, then calls the getters
                                  you wrote and prints the results or the errors

        Example:   program config_ok.txt getInt width getBool verbose
        Try the other config_*.txt files to see the different errors.
        evaluate.py runs the tests.

    There is no need to edit compile.bat for this exercise.
*/

////////////////////////////////////////////////////
// your code goes here

class ConfigError : public std::runtime_error {
public:
    ConfigError(const string& message) : std::runtime_error(message) {}
};

class FileError : public ConfigError {
public:
    FileError(const string& message) : ConfigError(message) {}
};

class FormatError : public ConfigError {
public:
    FormatError(const string& message) : ConfigError(message) {}
};

class MissingKeyError : public ConfigError {
public:
    MissingKeyError(const string& message) : ConfigError(message) {}
};

class ValueError : public ConfigError {
public:
    ValueError(const string& message) : ConfigError(message) {}
};

static string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

class Config {
private:
    map<string, string> settings;

public:
    Config(const string& filename) {
        ifstream file(filename);
        if (!file.is_open()) {
            throw FileError("cannot open file '" + filename + "'");
        }

        string line;
        int lineNumber = 0;
        while (getline(file, line)) {
            lineNumber++;
            string trimmed = trim(line);
            if (trimmed.empty() || trimmed[0] == '#') {
                continue;
            }

            size_t eqPos = line.find('=');
            if (eqPos == string::npos) {
                throw FormatError("line " + to_string(lineNumber) + ": missing '='");
            }

            string key = trim(line.substr(0, eqPos));
            string val = trim(line.substr(eqPos + 1));

            if (key.empty()) {
                throw FormatError("line " + to_string(lineNumber) + ": empty key");
            }

            if (settings.find(key) != settings.end()) {
                throw FormatError("line " + to_string(lineNumber) + ": duplicate key '" + key + "'");
            }

            settings[key] = val;
        }
    }

    bool has(const string& key) const {
        return settings.find(key) != settings.end();
    }

    string getString(const string& key) const {
        auto it = settings.find(key);
        if (it == settings.end()) {
            throw MissingKeyError("missing key '" + key + "'");
        }
        return it->second;
    }

    int getInt(const string& key) const {
        string val = getString(key);
        try {
            size_t pos = 0;
            int result = stoi(val, &pos);
            if (pos != val.length()) {
                throw ValueError("key '" + key + "' has invalid value '" + val + "'");
            }
            return result;
        }
        catch (const ValueError&) {
            throw;
        }
        catch (...) {
            throw ValueError("key '" + key + "' has invalid value '" + val + "'");
        }
    }

    double getDouble(const string& key) const {
        string val = getString(key);
        try {
            size_t pos = 0;
            double result = stod(val, &pos);
            if (pos != val.length()) {
                throw ValueError("key '" + key + "' has invalid value '" + val + "'");
            }
            return result;
        }
        catch (const ValueError&) {
            throw;
        }
        catch (...) {
            throw ValueError("key '" + key + "' has invalid value '" + val + "'");
        }
    }

    bool getBool(const string& key) const {
        string val = getString(key);
        if (val == "true") {
            return true;
        }
        if (val == "false") {
            return false;
        }
        throw ValueError("key '" + key + "' has invalid value '" + val + "'");
    }

    bool getBool(const string& key, bool defaultValue) const {
        if (!has(key)) {
            return defaultValue;
        }
        return getBool(key);
    }
};

// your code ends here
////////////////////////////////////////////////////

// Do not touch anything below this line
////////////////////////////////////////////////////

// Prints a message for the exception that is currently being handled
// (only call this from inside a catch block).
void printCurrentError()
{
    try {
        throw;
    }
    catch (const FileError& e)       { cout << "[file] "       << e.what(); }
    catch (const FormatError& e)     { cout << "[format] "     << e.what(); }
    catch (const MissingKeyError& e) { cout << "[key] "        << e.what(); }
    catch (const ValueError& e)      { cout << "[value] "      << e.what(); }
    catch (const ConfigError& e)     { cout << "[config] "     << e.what(); }
    catch (const exception& e)       { cout << "[unexpected] " << e.what(); }
}

// Runs one query on the config and prints one line with the result or the error.
void runQuery(const Config& config, const string& getter, const string& key, const string& arg)
{
    cout << getter << " " << key;
    if (getter == "getBoolOr")
        cout << " " << arg;
    cout << " -> ";

    try {
        if      (getter == "has")       cout << (config.has(key) ? "true" : "false");
        else if (getter == "getString") cout << config.getString(key);
        else if (getter == "getInt")    cout << config.getInt(key);
        else if (getter == "getDouble") cout << config.getDouble(key);
        else if (getter == "getBool")   cout << (config.getBool(key) ? "true" : "false");
        else if (getter == "getBoolOr") cout << (config.getBool(key, arg == "true") ? "true" : "false");
        else                            cout << "unknown getter";
    }
    catch (...) {
        printCurrentError();
    }
    cout << "\n";
}

int main(int argc, char* argv[]) {
    vector<string> args(argv + 1, argv + argc);

    // No arguments: run a demo.
    if (args.empty()) {
        args = { "config_ok.txt", "getString", "name", "getInt", "width", "getInt", "height",
                 "getDouble", "scale", "getBoolOr", "verbose", "false" };
    }

    try {
        Config config(args[0]);

        size_t i = 1;
        while (i < args.size()) {
            string getter = args[i];
            size_t needed = (getter == "getBoolOr") ? 3 : 2;   // getter, key (, default)
            if (i + needed > args.size()) {
                cout << "missing argument for " << getter << "\n";
                break;
            }
            runQuery(config, getter, args[i + 1], needed == 3 ? args[i + 2] : "");
            i += needed;
        }
    }
    catch (...) {
        printCurrentError();
        cout << "\n";
    }

    return 0;
}