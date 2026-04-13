// The product.cpp file
// Implemetation of the product class

#include "Product.h"
#include <cstring>

// Default constructor
Product::Product() {
  name[0] = '\0';
  price = 0.0;
  quantity = 0;
}

// Parameterized constructor
Product::Product(const char* n , double p, int q) {
   strncpy(name, n , 99);
   name[99] = '\0';
  price = p;
  quantity = q;
}

//copy constructor

Product::Product(const Product& other){
  strncpy(name, other.name, 99);
  name[99] = '\0';
  price = other.price;
  quantity = other.quantity;
  
    
}

// Assignment operator
Product& Product::operator=(const Product& other){
  if (this != &other) {
    strncpy(name, other.name, 99);
    name[99] = '\0';
    price = other.price;
    quantity = other.quantity;
  }
  return *this;
}

// Getters

const char* Product::getName() const {return name; }
double Product::getPrice() const {return price;}
int Product::getQuantity() const {return quantity;}

// setters

void Product::setName(const char* n){
  strncpy(name, n, 99);
  name[99] = '\0';
}
void Product::setPrice(double p) { price = p;}
void Product::setQuantity(int q) {quantity = q;}
