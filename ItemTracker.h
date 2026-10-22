// ItemTracker.h
//
// Author: Patrick Piah
// Date: 10/17/2026
// Purpose: Declares the ItemTracker class for CS 210 Project Three
//          (Corner Grocer item-tracking program). The class reads the
//          daily purchase record, counts how many times each item
//          appears using a map, backs that data up to frequency.dat
//          automatically, and offers lookup/list/histogram reporting.

#ifndef ITEM_TRACKER_H_
#define ITEM_TRACKER_H_

#include <string>
#include <map>

class ItemTracker
{
	public:
		// Reads inputFileName and immediately writes the frequency
		// backup file (backupFileName) with no user interaction, per
		// the assignment's "created at the beginning of the program"
		// requirement.
		ItemTracker(const std::string& inputFileName, const std::string& backupFileName);

		// Menu option 1: returns how many times itemName appears in
		// the input file (0 if it never appears).
		int GetItemFrequency(const std::string& itemName) const;

		// Menu option 2: prints every item paired with its frequency.
		void PrintFrequencyList() const;

		// Menu option 3: prints the same data as a text histogram,
		// one asterisk per occurrence.
		void PrintHistogram() const;

	private:
		// A map is used (as the assignment recommends) because it
		// automatically keeps items in alphabetical order and makes
		// counting/look-up simple: itemFrequencies[item]++ either
		// creates a new entry at 0 and increments it, or increments
		// an existing count.
		std::map<std::string, int> itemFrequencies;

		// Populates itemFrequencies by reading one item per line/word
		// from inputFileName.
		void LoadItemsFromFile(const std::string& inputFileName);

		// Writes the current itemFrequencies contents out to
		// backupFileName, one "item count" pair per line.
		void WriteBackupFile(const std::string& backupFileName) const;
};

#endif // ITEM_TRACKER_H_
