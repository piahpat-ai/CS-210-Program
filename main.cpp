// main.cpp
//
// Author: Patrick Piah
// Date: 10/17/2026
// Purpose: CS 210 Project Three - Corner Grocer item-tracking program.
//          Reads the day's purchase record (CS210_Project_Three_Input_File.txt),
//          backs it up to frequency.dat automatically, then presents a
//          menu that lets the user look up a single item's frequency,
//          print the full frequency list, print a histogram, or exit.

#include <iostream>
#include <limits>
#include "ItemTracker.h"

using namespace std;

// Displays the menu text and returns the user's validated choice (1-4).
// Re-prompts on non-numeric input or a number outside that range, so a
// bad keystroke can't crash the program or leave it stuck -- this is
// the "input validation" optional challenge called out in the directions.
int GetMenuChoice()
{
	int choice = 0;
	bool validChoice = false;

	while (!validChoice)
	{
		cout << "\nCorner Grocer Item Tracker" << endl;
		cout << "1. Search for an item's frequency" << endl;
		cout << "2. Print the frequency list for all items" << endl;
		cout << "3. Print a histogram of all items" << endl;
		cout << "4. Exit" << endl;
		cout << "Enter a choice (1-4): ";
		cin >> choice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid entry. Please enter a number between 1 and 4." << endl;
		}
		else if (choice < 1 || choice > 4)
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Invalid entry. Please enter a number between 1 and 4." << endl;
		}
		else
		{
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			validChoice = true;
		}
	}

	return choice;
}

int main()
{
	const string inputFileName = "CS210_Project_Three_Input_File.txt";
	const string backupFileName = "frequency.dat";

	// Loading the file and writing frequency.dat both happen inside the
	// constructor, with no menu shown yet, per the assignment's "created
	// at the beginning of the program without user intervention" rule.
	ItemTracker tracker(inputFileName, backupFileName);

	bool running = true;

	while (running)
	{
		int choice = GetMenuChoice();

		switch (choice)
		{
			case 1:
			{
				string itemName;
				cout << "Enter an item name to search for: ";
				getline(cin, itemName);

				int frequency = tracker.GetItemFrequency(itemName);
				cout << itemName << " was purchased " << frequency << " time(s)." << endl;
				break;
			}
			case 2:
				cout << "\nItem Frequency List" << endl;
				tracker.PrintFrequencyList();
				break;
			case 3:
				cout << "\nItem Frequency Histogram" << endl;
				tracker.PrintHistogram();
				break;
			case 4:
				cout << "Exiting the program. Goodbye!" << endl;
				running = false;
				break;
		}
	}

	return 0;
}
