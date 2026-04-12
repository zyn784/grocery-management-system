#ifndef INTERFACE_H 
#define INTERFACE_H

class Interface {
public:
      //Virtual destructor for cleanup of derived classes
      virtual ~Interface() {}
      virtual void run() = 0;

protected: 
      // This reads a valid integer from the range (min and max)
      int getValidInt(const char* prompt, int min, int max) const;

      // This keeps a valid positive double and it reprompts until valid
      double getValidDouble(const char* prompt) const;

      // This reads a non-empty string into buffer where max length = bufSize - 1
      void getValidString(const char* prompt, char* buffer, int bufSize) const;

      // This displays a list of department names from the global array
      void listDepartments() const;
  
};
#endif
