#include "ManagerInterface.h"
#include "Department.h"
#include "Product.h"
#include "CSVHandler.h"
#include <iostream>

//This code is a full implementation of manager menu operations.

using namespace std;

//Binds all three references so every member function can use departments, totalDepts, CSVFile.
ManagerInterface::ManagerInterface(Department*& depts, int& total, const char* file)
    : departments(depts), totalDepts(total), CSVFile(file){
}

void ManagerInterface::run()
{
    bool active = true;
    while (active)
    {
        showMenu();
        int choice = getValidInt("Enter your choice (1, 2, 3, 4, 5): ", 1, 5);
        if (choice == 1)
            listDepartments();
        else if (choice == 2)
            addDepartment();
        else if (choice == 3)
            addItemToDepartment();
        else if (choice == 4)
            saveChanges();
        else if (choice == 5)
            active = false;
        else
            cout << "Invalid choice. Please enter a number between 1 and 5." << endl;
    }
}

void ManagerInterface::showMenu() const
{
    cout << "==============================" << endl;
    cout << "    Manager Menu: " << endl;
    cout << "==============================" << endl;
    cout << "1. List Departments" << endl;
    cout << "2. Add Departments" << endl;
    cout << "3. Add Item to Departments" << endl;
    cout << "4. Save Changes" << endl;
    cout << "5. Exit" << endl;
    cout << "------------------------------" << endl;
}

//First option
void ManagerInterface::listDepartments() const
{
    cout << "  -- Departments --" << endl;
    Interface::listDepartments();
}

//Second option
void ManagerInterface::addDepartment()
{
    char deptName[100];
    getValidString("Enter department name: ", deptName, 100);
    Department* newArray = new Department[totalDepts + 1];
    for (int i = 0; i < totalDepts; i++)
        newArray[i] = departments[i];
    newArray[totalDepts] = Department(deptName);

    delete[] departments;
    departments = newArray;
    totalDepts++;

    cout << "  Department added successfully." << endl;
}

//Third option
void ManagerInterface::addItemToDepartment()
{
    if (totalDepts == 0)
    {
        cout << "No departments exist yet. Add a department first." << endl;
        return;
    }
    
    cout << "   --Select a department--  " << endl;
    Interface::listDepartments();
    int deptChoice = getValidInt("Enter department number (0 to go back): ", 0, totalDepts);
    if (deptChoice == 0)
        return;
    
    int deptIndex = deptChoice - 1;
    cout << "  --Items in " << departments[deptIndex].getName() << endl;
    int count = departments[deptIndex].getTotalItems();
    if (count == 0)
        cout << "No items yet." << endl;
    
    else
    {
        for (int i = 0; i < count; i++)
        {
            const Product& p = departments[deptIndex].getItem(i);
            cout << " " << (i + 1) << "." << p.getName() << " $" << p.getPrice() << " Quantity: " << p.getQuantity() << endl;
        }
    }

    char itemName[100];
    getValidString("Enter item name: ", itemName, 100);
    double price = getValidDouble("Enter item price: $");
    int qty = (int)getValidInt("Enter Item quantity: ", 1, 1000000);
    
    Product newProduct(itemName, price, qty);
    departments[deptIndex].addItem(newProduct);

    cout << "Item added successfully." << endl;
}

//Fourth option
void ManagerInterface::saveChanges() const
{
    if (saveCSV(CSVFile))
        cout << "Changes saved succesfully." << endl;
    else
        cout << "Error: could not save to the files." << endl;
}










