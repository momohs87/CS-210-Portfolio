# CS-210-Portfolio
Corner Grocer Item-Tracking Program (C++)


Project Summary & Problem Solved

For this project, I built a C++ inventory and item-tracking application for the Corner Grocer. The store needed a way to analyze daily purchase logs (CS210_Project_Three_Input_File.txt) so they could see how often specific items were bought and use that data to organize their store layout more efficiently. My program reads the raw text file of purchased items, counts the frequency of each item, automatically creates a backup file (frequency.dat), and provides an interactive menu where the user can look up a single item's count, print a full list of item frequencies, view a text-based histogram, or exit the program.

I did a strong job structuring the program using object-oriented programming principles by separating the class declaration (GroceryTracker.h), implementation (GroceryTracker.cpp), and user interface (main.cpp). Using std::map<std::string, int> made tracking and sorting item frequencies clean and reliable without needing complex manual sorting logic. I also implemented solid input validation on the menu so the program handles invalid entries gracefully instead of crashing or getting stuck in an infinite loop.

To make the code even stronger, more efficient, and more secure, I could improve how item lookups handle capitalization and edge cases—for example, normalizing all input strings to lowercase so searching for "apples" or "Apples" returns the exact same count. I could also add stronger file-handling checks to alert the user if the input file is empty or formatted unexpectedly, and break the menu loop in main.cpp into smaller helper functions to keep the main driver even cleaner.
support network.

The skills I practiced in this project—especially file I/O, associative containers (
