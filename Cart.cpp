#include "Cart.h"
#include<iostream>
#include <iomanip>
#include <cstring>
using namespace std;

Cart::Cart(); {
  cartItems = nullptr;
  quantities = nullptr;
  totalCount = 0;
  totalCost = 0.0;
}

Cart::~Cart();{
  delete[] cartItems;
  delete[] quantities;
  cartItems = nullptr;
  quantities = nullptr;
}

//This adds product to cart if it already exists increases quantity
void Cart::addItems(const Product& product, int qty){

  for (int i = 0; i < totalCount; i++){
    if (strcmp(cartItems[i].getName(), product.getName()) == 0) {
      quantities[i] += qty;
      totalCost += product.getPrice() * qty;
      return;
    }
  }

  Product* newItems = new Product[totalCount + 1];
  int* newQtys = new int[totalCount + 1];

  for (int i = 0; i < totalCount; i++) {
    newItems[i] = cartItems[i];
    newQtys[i] = quantities[i];
  }

  newItems[totalCount] = product;
  newQtys[totalCount] = qty;

  delete[] cartItems;
  delete[] quantities;
  cartItems = newItems;
  quantities = newQtys;

  totalCount++;
  totalCost += product.getPrice() * qty;
}

//This prints all the cart items
void Cart::listItems() const {
  if (totalCost == 0) {
    cout << "  Cart is empty.\n";
    return;
  }

  cout << " #  Item                     Qty        Price " << endl;
  cout << " ----------------------------------------------" << endl;

  for ( int i = 0; i < totalCount; i++){
    cout << "  " << (i + 1) << ". " << left << setw(22) << cartItems[i].getName() << right << setw(3) << quantities[i]
      << "   $" << fixed << setprecision(2) << (cartItems[i].getPrice() * quantities[i]) << endl;
  }
  cout << " Subtotal: $" << fixed << setprecision(2) << totalCost << endl;
  cout << "  Tax (13%): $" << fixed << setprecision(2) << (totalCost * 0.13) << endl;
  cout << " Total:   $" << fixed << setprecision(2) << getTotalWithTax() << endl;
  cout << "  " << endl;
  
}
int Cart::getTotalCount() const {
  return totalCount;
}
double Cart::getTotalCost() const {
  return totalCost;
}
double Cart::getTotalWithTax() const {
  return totalCost * 1.13;
}

//This clears the cart after checkout
void Cart::clear() {
  delete[] cartItems;
  delete[] quantities;
  cartItems = nullptr;
  quantities = nullptr;
  totalCount = 0;
  totalCost = 0.0;
}







