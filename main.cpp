#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sys/stat.h>
#include "./menu.h"

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::vector;

static vector<string> linesInUse;
// boolean to determine if data in memory has been saved.
static bool memoryDirty = false;
static string lastReadFilePath;

struct operationMode {
    char command;
    string description;
};

const int operationsCount = 7;

const operationMode operationModes[operationsCount] = {
    {'A', "Append a line."},
    {'P', "Print all stored lines, numbered."},
    {'D', "Delete a line by number"},
    {'I', "Insert a line before the selected line"},
    {'W', "Write stored lines to file"},
    {'E', "Exit"},
    {'R', "Read a file"}
};

static void outputLongestAndShortestLines(vector<string> data) {
    // Finds the shortest and longest string lengths in a vector, as well as the total number of lines.
    // Outputs to stdout.

    // Initialise lengths to normal values.
    size_t shortestLine = data[0].size();
    size_t longestLine = data[0].size();
    size_t totalLines = data.size();
    for (int i = 0; i < totalLines; i++) {
        size_t size = data[i].size();
        if (size < shortestLine) {
            shortestLine = size;
        }
        else if (size > longestLine) {
            longestLine = size;
        }
    }
    cout << "Longest line is " << longestLine << " characters long." << endl;
    cout << "Shortest line is " << shortestLine << " characters long." << endl;
    cout << "Total line count is " << totalLines << " lines." << endl;
}

static int validateMenuInput(string userInput) {
    // Converts a user-generated string into a setting selection; returns as an int from 0 - operationsCount.

    // Make sure user input is a single character; prevents intepretation of alternative words as commands.
    if (userInput.size() != 1) return -1;
    char userInputChar = toupper(userInput[0]);
    for (int i = 0; i < operationsCount; i++) {
        // Index settings -> command char
        if (userInputChar == operationModes[i].command) {
            return i;
        }
    }
    // Could not find operation mode user requested.
    return -1;
}

static int getMenuSelection() {
    // Display selectable options to choose from; return the user's selection as an int.

    string userOption;
    int userSelection = -1;
    cout << endl;
    for (int i = 0; i < operationsCount; i++) {
        cout << operationModes[i].command << " - " << operationModes[i].description << endl;
    }
    cout << endl << "Make a selection: ";
    while (getline(cin, userOption)) {
        userSelection = validateMenuInput(userOption);
        if (userSelection == -1) {
            cout << "Invalid input." << endl << endl << "Make a selection: ";
        }
        else break;
    }
    return userSelection;
}

static void writeToFile(string path, vector<string> data) {
    // Takes file path (path), data to write (data); writes data to file at ${path}.

    if (lastReadFilePath == path) {
        // Prevent freely overwriting the previously read file
        bool overwrite;
        getUserYN("Are you sure you want to overwrite the last read file? (y/n): ", overwrite);
        if (!overwrite) return;
    }
    std::ofstream file(path);
    for (int i = 0; i < data.size(); i++) {
        file << data[i] << endl;
    }
    file.close();
    outputLongestAndShortestLines(data);

}

static bool isFileExisting(string path) {
    // 'path' is the path to the file being queried.
    // Returns whether the path is to a file that exists.
    struct stat buf;
    return stat(path.c_str(), &buf) != -1;
}

static bool readFromFile(string path, vector<string>& data) {
    // 'path' is the path to the file, 'data' is the vector to store the file's data to.
    // Returns true when the data was written to memory, else false.
    if (!isFileExisting(path)) {
        cout << "File not found!";
        return false;
    }
    if (data.size() != 0 && memoryDirty) {
        // there is a file in memory && it is not identical to disk.
        bool deleteData;
        getUserYN("Forget current file? You will lose unsaved edits. (y/n): ", deleteData);
        if (deleteData) {
            data.clear();
        } else return false;
    }
    data.clear();
    std::ifstream file(path);
    string readLine;
    while (getline(file, readLine)) {
        data.push_back(readLine);
    }
    lastReadFilePath = path;
    outputLongestAndShortestLines(data);
    file.close();
    return true;
}

static void runAction(int action) {
    // Use action to determine code path.
    switch (action) {
        case 0: {
            // Append a line
            string userInputLine;
            getUserInput("Enter the line to append: ", userInputLine);
            linesInUse.push_back(userInputLine);
            memoryDirty = true;
            return;
        }
        case 1: {
            // Print every line (numbered)
            for (int i = 0; i < linesInUse.size(); i++) {
                cout << i + 1 << "\t" << linesInUse[i] << endl;
            }
            cout << endl;
            return;
        }
        case 2: {
            // Delete line by number
            int lineToDelete;
            getUserInputInt("Enter the line number to delete: ", lineToDelete);
            if (lineToDelete > linesInUse.size() || lineToDelete <= 0) {
                cout << "Invalid line number.";
                return;
            }
            // '- 1' to normalise to 0-indexed.
            linesInUse.erase(linesInUse.begin() + lineToDelete - 1);
            memoryDirty = true;
            return;
        }
        case 3: {
            // Insert a line before selected line
            string userInputLine;
            int userInputLineNumber;
            getUserInputInt("Enter the line number you would like to insert before: ", userInputLineNumber);
            getUserInput("Enter the line to insert: ", userInputLine);
            if (userInputLineNumber > linesInUse.size() || userInputLineNumber <= 0) {
                cout << "Invalid line number";
                return;
            }
            // Inserts new line before the existing line at the specified position (0 indexed, therefore - 1).
            linesInUse.insert(linesInUse.begin() + userInputLineNumber - 1, userInputLine);
            memoryDirty = true;
            return;
        }
        case 4: {
            // Write lines stored to a file
            string path;
            // Split line to read more comfortably.
            getUserInput("Please enter the path to the location where you would like to\nstore the data: ", path);
            writeToFile(path, linesInUse);
            memoryDirty = false;
            return;
        }
        case 5: {
            // Exit.
            if (memoryDirty) {
                bool exitWithoutSaving;
                getUserYN("Exit without saving? (y/n): ", exitWithoutSaving);
                if (!exitWithoutSaving) return;
            }
            cout << "Goodbye!";
            exit(0);
        }
        case 6: {
            // Read from file.
            string path;
            getUserInput("Please enter the path to the file you would like to open: ", path);
            // If file successfully read, memory must now be clean; else, it is in the same state it previously was.
            memoryDirty = readFromFile(path, linesInUse) ? false : memoryDirty;
            return;
        }
        default: {
            return;
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        readFromFile(argv[1], linesInUse);
    }
    while (true) {
        int userSelection = getMenuSelection();
        runAction(userSelection);
    }
}
