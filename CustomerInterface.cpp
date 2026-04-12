// CustomerInterface.cpp
// full implementation of customer menu and cart operations
// Member 4 owns this file

#include "CustomerInterface.h"
#include "Department.h"
#include "Product.h"
#include <iostream>
#include <iomanip>

using namespace std;

// access globals from main.cpp
extern Department* StoreDepartments;
extern int TotalDepartments;

// constructor - cart is default-constructed (empty)
CustomerInterface::CustomerInterface() {}

// Main loop
void CustomerInterface::run() {
  bool active = true; 
  while (active) {
    showMainMenu();
    int choice = getValidInt("  Enter your choice [1, 2, 3]: ", 1, 3);

    switch (choice) {
      case 1: showCartMenu();      break;
      case 2: browseDepartments(); break;
      case 3: active = false;      break; 
    }
  }
}

// main menu display
void CustomerInterface::showMainMenu() const {
  cout << "  Customer Menu \n";
  cout << "============================\n";
  cout << "  1. Show Cart\n";
  cout << "  2. Browse Departments\n";
  cout << "  3. Exit\n";
  cout << "-----------------------------\n";
}

// cart sub-menu
void CustomerInterface::showCartMenu() {
  bool inCart = true;
  while (inCart) {
    cout << "\n -- Cart Menu --\n";
    cout << "  1. List Items\n";
    cout << "  2. Checkout\n";
    cout << "  3. Return to Main Menu\n";
    cout << "-------------------------------\n";

    int choice = getValidInt("  Enter your choice [1, 2, 3]: ", 1, 3);

    switch (choice) {
      case 1:
        showCartItems();
        break;
      case 2:
        checkout();
        if(cart.getTotalCount() == 0) {
          // cart was just cleared - go back to main menu
          inCart = false;
        }
        break;
      case 3:
        inCart = false;
        break;
    }
  }
}

// show all items in cart
void CustomerInterface::showCartItems() const {
  cout << "\n -- Your Cart --\n";
  cart.listItems();
}

// checkout
void CustomerInterface::checkout() {
  if (cart.getTotalCount() == 0) {
    cout << "  No items in the cart.\n";
    return; 
  }

  // show final summary before clearing 
  cart.listItems();
  cout << "\n Thank you for your purchase!\n";
  cart.clear();
}

// browse departmensts sub-menu
void CustomerInterface::browseDepartments() {
  bool browsing = true;
  while (browsing) {
    cout << "\n --Departments --\n";
    Interface::listDepartments();
    cout << "\n  1. List Items of a Department\n";
    cout << "  2. Go Back to Main Menu\n";
    cout << "-------------------------------\n";

    int choice = getValidInt("  Enter your choice [1, 2]: ", 1, 2);

    if (choice == 1) {
      if(TotalDepartments == 0) {
        cout << "  [!] No departements available yet.\n";
        continue;
      }
      // prompt for a department number
      int deptChoice = getValidInt(
          "  Enter department number [0 to go back]: ", 0, TotalDepartments);
      if (deptChoice == 0) continue;

      listItemsInDepartment(deptChoice - 1);
    } else {
        browsing = false;
    }
  }
}

// list items in a specific department
void CustomerInterface::listItemsInDepartment(int deptIndex) {
  bool inDept = true;
  while (inDept) {
    Department& dept = StoreDepartments[deptIndex];
    cout << "\n  -- " << dept.getName() << "  --\n";

    int numItems = dept.getTotalItems();
    if (numItems == 0) {
      cout << "  (No items in this department)\n";
      return;
    }

    //print items
    for (int i = 0; i < numItems; i++) {
      const Product& p = dept.getItem(i);
      cout << " " << (i + 1) << ". "
           << left << setw(22) << p.getName()
           << "$" << fixed << setprecision(2)
           << p.getPrice() << " per unit\n";
    }

    cout << "\n  1. Add Item to Cart\n";
    cout << "  2. Go Back to browse Departments\n";
    cout << "-------------------------------\n";

    int choice = getValidInt("  Enter your choice [1, 2]: ", 1, 2);

    if (choice == 1) {
      addItemToCart(deptIndex);
    } else {
      inDept = false;
    }
  }
}

// add a specific item to the cart
void CustomerInterface::addItemToCart(int deptIndex) {
  Department& dept = StoreDepartments[deptIndex];
  int numItems = dept.getTotalItems();

  if (numItems == 0) {
    cout << "  [!] No items available to add.\n";
    return;
  }
  int itemChoice = getValidInt(
      "  Enter item number to buy [0 to go back]: ", 0, numItems);
  if (itemChoice == 0) return;

  int itemIndex = itemChoice - 1;

  int qty = getValidInt("  Enter quantity: ", 1, 100000);

  cart.addItem(dept.getItem(itemIndex), qty);
  cout << "  Item added to cart.\n";
}



























