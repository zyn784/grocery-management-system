# PRG-Project-

# Grocery Store Management System
 
A C++ console application that simulates a grocery store with separate interfaces for managers and customers.
 
## How to Build and Run
 
```bash
make        # compiles the program
make run    # compiles and runs the program
make clean  # removes compiled files
```
 
## Features
 
### Manager Interface
- List all departments
- Add new departments
- Add items to departments (name, price, quantity)
- Save all changes to a CSV file
 
### Customer Interface
- Browse departments and view items
- Add items to cart with quantity
- View cart with subtotal, tax (13%), and total
- Checkout and clear cart
 
## Project Structure
 
| File | Description |
|------|-------------|
| `main.cpp` | Entry point, role selection menu, global variables |
| `Product.h / .cpp` | Represents a single store item |
| `Department.h / .cpp` | Holds a department name and its products |
| `Cart.h / .cpp` | Customer shopping cart with tax calculation |
| `Interface.h / .cpp` | Base class with shared input validation methods |
| `ManagerInterface.h / .cpp` | Manager menu and operations |
| `CustomerInterface.h / .cpp` | Customer menu and operations |
| `CSVHandler.h / .cpp` | Reads and writes store data to CSV |
 
## Global Variables (main.cpp)
 
```cpp
Department* StoreDepartments = nullptr;
int TotalDepartments = 0;
const char* csvFile = "store_data.csv";
```
These are accessed across files using the `extern` keyword.
 
## CSV Format
 
```
<Total Departments>
<Department Name>, <Total Items>
<Item Name>, <Price>, <Quantity>
...
```
 
**Example:**
```
2
Dairy, 2
Milk, 3.99, 50
Butter, 5.49, 30
Produce, 1
Bananas, 1.29, 100
```
 
## Sample Departments and Items
 
| Department | Item | Price | Quantity |
|------------|------|-------|----------|
| Dairy | Milk | 3.99 | 50 |
| Dairy | Butter | 5.49 | 30 |
| Dairy | Cheddar Cheese | 6.99 | 25 |
| Bakery | White Bread | 2.99 | 40 |
| Bakery | Bagels | 4.49 | 20 |
| Bakery | Muffins | 3.79 | 15 |
| Produce | Bananas | 1.29 | 100 |
| Produce | Apples | 3.49 | 60 |
| Produce | Carrots | 2.19 | 45 |
| Frozen Foods | Frozen Pizza | 7.99 | 30 |
| Frozen Foods | Ice Cream | 5.99 | 25 |
| Frozen Foods | Frozen Fries | 3.49 | 40 |
 
## Implementation Notes
 
- No STL vectors or lists used — all arrays are dynamically allocated
- Inheritance: `ManagerInterface` and `CustomerInterface` both derive from `Interface`
- Polymorphism: `main.cpp` uses an `Interface*` pointer assigned to the appropriate derived class
- Data persists between runs via the CSV file
- All input is validated and re-prompted on bad input
