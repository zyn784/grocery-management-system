#include <iostream>
#include <limits>
#include "Department.h"
#include "Interface.h"
#include "ManagerInterface.h"
#include "CustomerInterface.h"
#include "CSVHandler.h"
using namespace std;

Department* StoreDepartments = nullptr;
int TotalDepartments = 0;
const char* csvFile = "store_data.csv";

int main(){
  //This loads the existing data from CSV
  if (loadCSV(csvFile)) {
    cout << " [Store data loaded from " << csvFile << "]\n\n";
  }

  bool running = true;
  while (running) {
    //This is the role selection menu
    cout << "  Grocery Store Management\n"; 
    cout << " ---------------------------" << endl;
    cout << " 1. Customer\n";
    cout << " 2. Manager\n";
    cout << " 3. Exit\n";

    int choice;
    bool validChoice = false;
    while(!validChoice) {
      cout << " Enter your choice [1, 2, 3]:  ";
      if(cin >> choice) {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        if(choice >=1 && choice <= 3){
          validChoice = true;
        }
        else{
          cout << " Invalid input. Please enter 1, 2, or 3." << endl;
        }
      }
      else{
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << " Invalid input. Please enter 1, 2, or 3." << endl;
      }
    }
    Interface* ui = nullptr;

    if(choice == 1) {
      ui = new CustomerInterface();
    }
    else if (choice == 2) {
      ui = new new ManagerInterface(StoreDepartments, TotalDepartments, csvFile);
    }
    else{
      running = false;
    }
    if (ui != nullptr) {
      ui->run();
      delete ui;
      ui = nullptr;
    }
    cout << "\n";
  }

  delete[] StoreDepartments;
  StoreDepartments = nullptr;

  cout << " Goodbye!" << endl;
  return 0;
}



