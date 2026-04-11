#Make file for Grocery Store Management System
#To Run: make (this builds the program)
#        make run (this builds and runs the program)
#        make clean (this removes the compiled files)

#This is the compiler to use
CXX = g++
#This says to use c++ standard and show warnings
CXXFLAGS = -std=c++11 -Wall -Wextra

#This is the final executable
TARGET = grocery

#This is the list of all cpp files
SRCS = main.cpp \
       Product.cpp \
       Department.cpp \
       CSVHandler.cpp \
       Cart.cpp \
       Interface.cpp \ 
       ManagerInterface.cpp \ 
       CustomerInterface.cpp \

#Converts all .cpp files into .o files
OBJS = $(SRCS:.cpp = .o)

# This is the Default Target
all: $(TARGET)
$(TARGET): $(OBJS)
    $(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

%.o: %.cpp
       $(CXX) $(CXXFLAGS) -c $< -o $@
run: all
       ./$(TARGET)
clean:
       rm -f $(OBJS) $(TARGET)
