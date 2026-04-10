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

void Cart::listItems() const {
  if (totalCost == 0) {
    cout << "  Cart is empty.\n";
    return;
  }

  cout << 
}







