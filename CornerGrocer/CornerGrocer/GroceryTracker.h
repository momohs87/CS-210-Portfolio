#ifndef GROCERY_TRACKER_H
#define GROCERY_TRACKER_H

#include <string>
#include <map>

using namespace std;

/*
 * Class: GroceryTracker
 * Purpose: Reads daily purchase records from an input file, tallies item frequencies
 *          using a std::map, creates a backup data file (frequency.dat), and provides
 *          menu-driven query, list, and histogram reporting.
 */
class GroceryTracker {
public:
    // Constructor initializes input/output filenames
    GroceryTracker(const string& inputFile, const string& backupFile);

    // Reads input file, populates frequency map, and writes backup file
    bool LoadAndBackupData();

    // Menu Option 1: Returns frequency of a specific item (case-insensitive search)
    int GetItemFrequency(const string& itemName) const;

    // Menu Option 2: Displays all items and their numeric purchase frequencies
    void PrintAllFrequencies() const;

    // Menu Option 3: Displays a text-based asterisk histogram for all items
    void PrintHistogram() const;

private:
    string inputFileName;
    string backupFileName;
    map<string, int> itemFrequencies;

    // Helper function to normalize strings (capitalizes first letter, lowercase rest)
    string FormatItemName(const string& rawName) const;

    // Helper function to write frequency.dat automatically on startup
    bool WriteBackupFile() const;
};

#endif
