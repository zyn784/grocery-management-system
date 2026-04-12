#ifndef CUSTOMERINTERFACE_H
#define CUSTOMERINTERFACE_H

// customerInterface.h
// derived class from Interface
// Handles browsing, adding to cart, and checkout
// Member 4 owns this file.

#include "Interface.h"
#include "cart.h"

class CustomerInterface : public Interface {
public:
  // Constructor - creates a fresh cart
  CustomerInterface();

  // runs the customer main menu loop
  void run() override;

private:
  Cart cart; // the customer's shopping cart

  // sub menus
  void showMainMenu() const;
  void showCartMenu();
  void browseDepartments();

  // cart actions
  void showCartItems() const;
  void checkout();

  // department browsing
  void listItemsInDepartment(int deptIndex);
  void addItemToCart(int deptIndex);

};
#endif
