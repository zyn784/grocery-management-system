#ifndef MANAGERINTERFACE_H
#define MANAGERINTERFACE_H
#include "Interface.h"

/*This is derived class from manager interface.
  It handles all manager operations such as listing, adding departments and items, saving to CSV.*/

class ManagerInterface : public Interface
{
public:
    void run() override;
}
