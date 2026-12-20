#include "GroceryTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>

using namespace std;

// Constructor
GroceryTracker::GroceryTracker(const string& inputFile, const string& backupFile) {
    inputFileName = inputFile;
    backupFileName = backupFile;
}

// Normalizes user input (e.g., "potatoes" or "POTATOES" -> "Potatoes")
string GroceryTracker::FormatItemName(const string& rawName) const {
    if (rawName.empty()) {
        return "";
    }

    string formatted = rawName;
    formatted[0] = static_cast<char>(toupper(static_cast<unsigned char>(formatted[0])));
    for (size_t i = 1; i < formatted.length(); ++i) {
        formatted[i] = static_cast<char>(tolower(static_cast<unsigned char>(formatted[i])));
    }
    return formatted;
}

// Reads CS210_Project_Three_Input_File.txt and triggers automatic frequency.dat creation
bool GroceryTracker::LoadAndBackupData() {
    ifstream inFS(inputFileName);
    if (!inFS.is_open()) {
        cerr << "Error: Could not open input file '" << inputFileName << "'." << endl;
        return false;
    }

    string item;
    while (inFS >> item) {
        string normalizedItem = FormatItemName(item);
        // Increment item count in map (automatically inserts with 0 if not present)
        itemFrequencies[normalizedItem]++;
    }

    inFS.close();

    // Immediately create backup file without user intervention
    return WriteBackupFile();
}

// Writes all accumulated frequencies to frequency.dat
bool GroceryTracker::WriteBackupFile() const {
    ofstream outFS(backupFileName);
    if (!outFS.is_open()) {
        cerr << "Error: Could not create backup file '" << backupFileName << "'." << endl;
        return false;
    }

    for (const auto& pair : itemFrequencies) {
        outFS << pair.first << " " << pair.second << endl;
    }

    outFS.close();
    return true;
}

// Option 1: Look up a single item's purchase count
int GroceryTracker::GetItemFrequency(const string& itemName) const {
    string formattedName = FormatItemName(itemName);
    auto it = itemFrequencies.find(formattedName);

    if (it != itemFrequencies.end()) {
        return it->second;
    }
    return 0;
}

// Option 2: Print numeric frequency table
void GroceryTracker::PrintAllFrequencies() const {
    cout << "\n==========================================" << endl;
    cout << "         ITEM PURCHASE FREQUENCIES        " << endl;
    cout << "==========================================" << endl;

    for (const auto& pair : itemFrequencies) {
        cout << left << setw(16) << pair.first << " " << pair.second << endl;
    }
    cout << "==========================================\n" << endl;
}

// Option 3: Print asterisk histogram
void GroceryTracker::PrintHistogram() const {
    cout << "\n==========================================" << endl;
    cout << "         ITEM PURCHASE HISTOGRAM          " << endl;
    cout << "==========================================" << endl;

    for (const auto& pair : itemFrequencies) {
        cout << left << setw(16) << pair.first << " ";
        for (int i = 0; i < pair.second; ++i) {
            cout << "*";
        }
        cout << endl;
    }
    cout << "==========================================\n" << endl;
}
