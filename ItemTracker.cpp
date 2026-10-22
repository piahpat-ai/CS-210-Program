// ItemTracker.cpp
//
// Author: Patrick Piah
// Date: 10/17/2026
// Purpose: Implements the ItemTracker class declared in ItemTracker.h.

#include <iostream>
#include <fstream>
#include <stdexcept>
#include "ItemTracker.h"

using namespace std;

ItemTracker::ItemTracker(const string &inputFileName, const string &backupFileName)
{
	// Build the frequency map from the day's purchase record, then
	// immediately back it up to frequency.dat. Both happen here, in
	// the constructor, so the backup file exists before the user is
	// ever shown a menu -- no user interaction is required for it.
	LoadItemsFromFile(inputFileName);
	WriteBackupFile(backupFileName);
}

void ItemTracker::LoadItemsFromFile(const string &inputFileName)
{
	ifstream inputFile(inputFileName);

	if (!inputFile.is_open())
	{
		// Without the input file there is nothing to track, so this
		// is treated as a fatal setup error rather than something the
		// program can recover from.
		throw runtime_error("Unable to open input file: " + inputFileName);
	}

	string itemName;

	// Each purchased item is stored on its own line/word in the file,
	// so reading with >> one token at a time and incrementing that
	// item's count builds the full frequency table.
	while (inputFile >> itemName)
	{
		itemFrequencies[itemName]++;
	}

	inputFile.close();
}

void ItemTracker::WriteBackupFile(const string &backupFileName) const
{
	ofstream backupFile(backupFileName);

	if (!backupFile.is_open())
	{
		throw runtime_error("Unable to create backup file: " + backupFileName);
	}

	// A map keeps its keys sorted, so this naturally writes the
	// backup out in alphabetical order.
	for (const auto &entry : itemFrequencies)
	{
		backupFile << entry.first << " " << entry.second << endl;
	}

	backupFile.close();
}

int ItemTracker::GetItemFrequency(const string &itemName) const
{
	auto result = itemFrequencies.find(itemName);

	if (result == itemFrequencies.end())
	{
		// Item was never purchased that day.
		return 0;
	}

	return result->second;
}

void ItemTracker::PrintFrequencyList() const
{
	for (const auto &entry : itemFrequencies)
	{
		cout << entry.first << " " << entry.second << endl;
	}
}

void ItemTracker::PrintHistogram() const
{
	for (const auto &entry : itemFrequencies)
	{
		cout << entry.first << " ";

		// Print one asterisk per occurrence of this item.
		for (int i = 0; i < entry.second; ++i)
		{
			cout << "*";
		}

		cout << endl;
	}
}
