// Department.cpp
// This implements the department class

#include "Department.h"
#include <cstring>
#include <iostream>

// default constructor
Department::Department(){
	name[0] = '\0';
	items = nullptr;
	totalItems = 0;
}

// parameterized constructor
Department::Department(const char* n) {
	strncpy(name , n , 99);
	name[99] = '\0';
	items = nullptr;
	totalItems = 0;

}

	// copy constructor
Department::Department(const Department& other){
	strncpy(name , other.name , 99);
	name[99] = '\0';
	totalItems = other.totalItems;

	if (totalItems > 0 ) {
		items = new Product[totalItems];
		for (int i =0 ; i < totalItems ; i++) {
			items[i] = other.items[i];
		}
	} else{
		items = nullptr;
	}
}

// Assignment operator
Department& Department::operator=(const Department& other){
	if(this != &other){
		// free existing memory
		delete[] items;

		strncpy(name, other.name, 99);
		name[99] = '\0';
		totalItems = other.totalItems;

		if(totalItems > 0 ) {
			items = new Product[totalItems];
			for (int i = 0 ; i < totalItems; i++){
				items[i] = other.items[i];
			}
		} else {
			items = nullptr;
		}
	}
	return *this;
}

// destructor 

Department::~Department() {
	delete[] items;
	items = nullptr;
	
}

// getter

const char* Department::getName() const {return name;}
int Department::getTotalItems() const {return totalItems;}

Product& Department::getItem(int index){
	// ensure index is valid
	return items[index];
}

const Product& Department::getItem(int index) const {
	return items[index];
}

// mutators

void Department::setName(const char* n){
	strncpy(name, n ,99);
	name[99] = '\0';
	
}

// adds a product by growing arry

void Department::addItem(const Product& product){
	// Allocate a new arry 
	Product* newItems = new Product[totalItems + 1];

	// copy existing item into the new array
	for(int i = 0 ; i < totalItems;i++){
		newItems[i] = items[i];
	}

	// Add the new product at the end
	newItems[totalItems] = product;

	// free old array and point to new one
	delete[] items;
	items = newItems;
	totalItems++;
}


















	
