#ifndef DEPARTMENT_H
#define DEPARTMENT_H


// Department.h
// Represents one department (e.g Dairy)

#include "Product.h"
class Department{
  private:
      char name[100];
      Product* items;
      int totalItems;
  public:
// default constructor
        Department();
// parameterized constructor
        Department(const char* name);
//copy constructor
        Department(const Department& other);
// Assignment operator 
        Department& operator=(const Department& other);

// destructor 
        ~Department();

// getter
   const char* getName() const;
   int getTotalItems() const;

// Return a reference
   Product& getItem(int index);
   const Product& getItem(int index) const;

// mutators
   void setName(const char* name);

// adds a new product t0 the department.
// Dynamically grows the items array by 1
   void addItem(const Product& product);
};

#endif
