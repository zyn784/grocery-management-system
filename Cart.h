#ifndef CART_H
#define CART_H
#include "Product.h"

class Cart{
private:
    Product* cartItems;
    int* quantities;
    int totalCount;
    double totalCost;

public:
  Cart();

  ~Cart();

  //This adds a product with a given quantity and if that product already exists adds to the existing quantity
  void addItem(const Product& product, int qty);

  //This returns all the items with item number, name, price and quantity
  void listItems() const;

  //This returns the total number of unique items in the cart
  int getTotalCount() const;

  //This returns the total cost before tax
  double getTotalCost() const;

  //This returns the total cost with 13% tax
  double getTotalWithTax() const;

  //This clears the cart
  void clear();
};

#endif
