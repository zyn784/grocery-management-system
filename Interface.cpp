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
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
      if (value >= min && value <= max) {
        return value;
      }  
    }
    else{
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << " [!] Invalid input. Please enter a number between " << min <<  "and " << max << ".\n";
  }
}
//This reads a positive double
double Interface::getValidDouble(const char* prompt) const{
  double value;
  while (true){
    cout << prompt;
    if(cin >> value){
      cin.ignore(numeric_limits<streamsize>::max(),'\n');
      if(value > 0.0){
        return value;
      }
    }
    else{
      cin.clear();
      cin.ignore(numeric_limits<streamsize>::max(),'\n');
    }
    cout << " [!] Invalid input. Please enter a positive number.\n";
  }
}
//This reads a non-empty string
void Interface::getValidString(const char* prompt, char* buffer, int bufSize) const{
  while(true){
    cout << prompt;
    cin.getline(buffer, bufSize);
    bool hasContent = false;
    for (int i = 0; buffer[i] != '\0'; i++){
      if(buffer[i] != ' ' && buffer[i] != '\t'){
        hasContent = true;
        break;
      }
    }
    if (hasContent) return;
    cout << " [!] Input cannot be empty. Please try again.\n";
  }
}

void Interface::listDepartments() const {
  if (TotalDepartments == 0) {
    cout << "  (No departments available)\n";
    return;
  }
  for (int i = 0; i < TotalDepartments; i++) {
    cout << "  " << (i + 1) << ". " << StoreDepartments[i].getName() << endl;
  }
}







