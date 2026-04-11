// CSVHandler.cpp
// Reads and writes the store data in CSV format:


#include "CSVHandler.h"
#include "Department.h"
#include "Product.h"
#include <fstream>
#include <cstring>
#include <cstdlib>


extern Department* StoreDepartments;
extern int TotalDepartments;

// Helper: strips leading/trailing whitespace from a char array in-place
static void trim(char* str) {
    if (!str || str[0] == '\0') return;

    // Trim leading spaces
    int start = 0;
    while (str[start] == ' ' || str[start] == '\t') start++;

    // Shift left
    int i = 0;
    while (str[start + i]) {
        str[i] = str[start + i];
        i++;
    }
    str[i] = '\0';

    // Trim trailing spaces
    int end = (int)strlen(str) - 1;
    while (end >= 0 && (str[end] == ' ' || str[end] == '\t' || str[end] == '\r' || str[end] == '\n')) {
        str[end] = '\0';
        end--;
    }
}

// Loads CSV data into global StoreDepartments.
// Returns false if the file cannot be opened (first run).
bool loadCSV(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        // File doesn't exist yet — that's fine on first run
        return false;
    }

    char line[256];

    // --- Read total departments ---
    file.getline(line, 256);
    trim(line);
    int numDepts = atoi(line);
    if (numDepts <= 0) {
        file.close();
        return false;
    }

    // Free any existing data
    delete[] StoreDepartments;
    StoreDepartments = new Department[numDepts];
    TotalDepartments = numDepts;

    for (int d = 0; d < numDepts; d++) {
        // --- Read "DeptName, totalItems" line ---
        file.getline(line, 256);
        trim(line);

        // Split on the last comma to get name and item count
        char deptName[100] = "";
        int numItems = 0;

        // Find last comma
        int lastComma = -1;
        int len = (int)strlen(line);
        for (int k = len - 1; k >= 0; k--) {
            if (line[k] == ',') { lastComma = k; break; }
        }

        if (lastComma >= 0) {
            strncpy(deptName, line, lastComma);
            deptName[lastComma] = '\0';
            trim(deptName);
            numItems = atoi(line + lastComma + 1);
        }

        StoreDepartments[d].setName(deptName);

        // --- Read each item line ---
        for (int i = 0; i < numItems; i++) {
            file.getline(line, 256);
            trim(line);

            // Format: name, price, quantity
            char itemName[100] = "";
            double price = 0.0;
            int qty = 0;

            // Split by commas
            char* token = strtok(line, ",");
            if (token) { strncpy(itemName, token, 99); trim(itemName); }
            token = strtok(nullptr, ",");
            if (token) { price = atof(token); }
            token = strtok(nullptr, ",");
            if (token) { qty = atoi(token); }

            Product p(itemName, price, qty);
            StoreDepartments[d].addItem(p);
        }
    }

    file.close();
    return true;
}

// Saves global StoreDepartments to CSV.
bool saveCSV(const char* filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }

    // Write total departments
    file << TotalDepartments << "\n";

    for (int d = 0; d < TotalDepartments; d++) {
        // Write dept name and item count
        file << StoreDepartments[d].getName() << ", "
             << StoreDepartments[d].getTotalItems() << "\n";

        // Write each item
        for (int i = 0; i < StoreDepartments[d].getTotalItems(); i++) {
            const Product& p = StoreDepartments[d].getItem(i);
            file << p.getName() << ", "
                 << p.getPrice() << ", "
                 << p.getQuantity() << "\n";
        }
    }

    file.close();
    return true;
}

