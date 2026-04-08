#include "Interface.h"
#include "Department.h"
#include <iostream>
#include <limits>
using namespace std;

extern Department* StoreDepartments;
extern int TotalDepartments;

//This reads an integer in the range (min - max), then reprompt on a bad input
int Interface::getValidInt(const char* prompt, int min, int max) const{
  int value;
  while (true){
    cout << prompt;
    if (cin >> value){
      cin.ignore(numeric_limits<streamsize>max(), '\n');
      if (value   >= min && value <= max) {
        return value;
      }  
    }
    else{
      cin.clear();
      cin.ignore(numeric_limits<streamsize>max(), '\n');
    }
    cout << " [!] Invalid input. Please enter a number between " << min "and " << max << ".\n";
  }
}
