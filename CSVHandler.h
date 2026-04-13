#ifndef CSVHANDLER_H
#define CSVHANDLER_H

// CSVHandler.h
// handles reading and writing the store csv data file

// Read CSV file into the global StoreDepartment array
// Returns true on  success, false if file doesnt exist

bool loadCSV(const char* filename);

// writes current global storedepartment array to CSV file
// return true on success.
bool saveCSV(const char* filename);

#endif
