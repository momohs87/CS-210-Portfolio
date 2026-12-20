/*
 * Project: Corner Grocer Item-Tracking Program
 * Course: CS-210 Programming Languages
 * Description: Analyzes daily grocery purchase records, generates a backup frequency.dat
 *              file on startup, and provides an interactive menu for querying item counts
 *              and viewing frequency reports/histograms.
 */

#include <iostream>
#include <string>
#include <limits>
#include "GroceryTracker.h"

using namespace std;

// Displays the main user menu
void DisplayMenu() {
    cout << "******************************************" << endl;
    cout << "*      CORNER GROCER ITEM TRACKER        *" << endl;
    cout << "******************************************" << endl;
    cout << "1. Search for an item's frequency" << endl;
    cout << "2. Print frequency of all items" << endl;
    cout << "3. Print histogram of all items" << endl;
    cout << "4. Exit program" << endl;
    cout << "******************************************" << endl;
    cout << "Enter your choice (1-4): ";
}

// Validates integer menu input to prevent infinite loops on non-numeric entries
int GetValidatedMenuChoice() {
    int choice;
    while (true) {
        if (cin >> choice && choice >= 1 && choice <= 4) {
            // Clear trailing newline from input buffer
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return choice;
        }
        else {
            cout << "Invalid input. Please enter a number between 1 and 4: ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

int main() {
    const string INPUT_FILE = "CS210_Project_Three_Input_File.txt";
    const string BACKUP_FILE = "frequency.dat";

    // Instantiate tracker and automatically process input + create frequency.dat
    GroceryTracker tracker(INPUT_FILE, BACKUP_FILE);
    if (!tracker.LoadAndBackupData()) {
        cout << "Program terminated due to file error." << endl;
        return 1;
    }

    int menuChoice = 0;
    string searchItem;

    // Main application loop
    while (menuChoice != 4) {
        DisplayMenu();
        menuChoice = GetValidatedMenuChoice();

        switch (menuChoice) {
        case 1: {
            cout << "\nEnter the item name to search for: ";
            getline(cin, searchItem);

            int count = tracker.GetItemFrequency(searchItem);
            cout << "-> " << searchItem << " was purchased " << count
                << (count == 1 ? " time." : " times.") << "\n" << endl;
            break;
        }
        case 2:
            tracker.PrintAllFrequencies();
            break;
        case 3:
            tracker.PrintHistogram();
            break;
        case 4:
            cout << "\nExiting Corner Grocer Item Tracker. Goodbye!" << endl;
            break;
        }
    }

    return 0;
}
