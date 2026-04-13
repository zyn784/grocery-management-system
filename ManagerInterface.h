#ifndef MANAGERINTERFACE_H
#define MANAGERINTERFACE_H
#include "Interface.h"
#include "Department.h"

/*This is derived class from manager interface.
  It handles all manager operations such as listing, adding departments and items, saving to CSV.*/

class ManagerInterface : public Interface
{
public:
    /*Constructor receives the shared globals by reference so this class can read and modify them.
    Department*& is a reference-to-pointer so addDepartment() can reassign StoreDepartments in main.cpp*/
    ManagerInterface(Department*& depts, int& total, const char* file);
    void run() override; //main menu loop

private:
    Department*& departments;    //Allows reassignment
    int& totalDepts;             //modifications reflect in main
    const char* CSVFile;

    void showMenu() const;          //Displays main menu options
    void listDepartments() const;   //Print list of departments
    void addDepartment();           //Ask for a new department name and add it
    void addItemToDepartment();
    void saveChanges() const;
};

#endif
