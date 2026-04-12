#ifndef MANAGERINTERFACE_H
#define MANAGERINTERFACE_H
#include "Interface.h"

/*This is derived class from manager interface.
  It handles all manager operations such as listing, adding departments and items, saving to CSV.*/

class ManagerInterface : public Interface
{
public:
    void run() override; //main menu loop

private:
    void showMenu() const;          //Displays main menu options
    void listDepartments() const;   //Print list of departments
    void addDepartment();           //Ask for a new department name and add it
    void addItemToDepartment();
    void saveChanges() const;
};

#endif
