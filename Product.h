#ifndef PRODUCT_H
#define PRODUCT_H

// Product.h
// Represent a single item in the grocery store
Class Product {
  private: 
      char name[100];
      double price;
      int quantity;
  
  public:
       // default constructor
    Product();
      // Parameterized constructor
    Product(const char* name , double price, int quantity);

      // copy constructor 
    Product(const Product& other);

      //Assignment operator

      Product& operator=(const Product& other);

      // Getters

      const char* getName() const;
      double getPrice() const;
      int getQuantity() const;

      // setters 
      void setName(const char* name);
      void setPrice(double price);
      void setQuantity(int quantity);
};

#endif
