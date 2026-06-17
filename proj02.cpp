#include <iostream>
#include <string> // Allows to use string type
#include <unistd.h> // For linux system calls
#include <cstdlib> // Used for converting buffer size
#include <fcntl.h> // For linux flags
#include <sys/stat.h> // For directory and file information


using namespace std;

int main( int argc, char* argv[]){
  string srcFile;
  string destFile;
  int bSize = 64; // Default buffer size
  int fileCount = 0;
  bool append = false;
  bool truncate = false;

  // Goes through each argument passed in and sees if its a file or a flag
  for (int i = 1; i < argc; i++) {
    string arg = argv[i];
    
    if (arg[0] == '-') // Checks to see if flag is provided
    {
      if (arg == "-a") 
      {
        append = true; // Sets append flag to true
      }
      else if (arg == "-t")
      {
        truncate = true; // Sets truncate flag to true
      }
      else if (arg == "-b") {
        // Sees if new buffer size is passed in
        if ( i + 1 < argc) 
        {
          try
          {
          bSize = stoi(argv[++i]);
          if (bSize <= 0) 
          {
            cerr << "Buffer size must be greater than 0" << endl; // If buffer size is 0 or negative
            return 1;
          }
          } catch (exception &e)
          {
            cerr << "Invalid buffer size" << endl; // If buffer size is not an integer
            return 1;
          }
        }
        else
        {
          cerr << "This option requires a new buffer size" << endl; // If no buffer size is provided
          return 1;
        } 
      }
    }
    else
    // If argument is not a flag, it's a file
    {
      if (fileCount == 0)
      {
        srcFile = arg;
      }
      else if (fileCount == 1)
      {
        destFile = arg;
      }
      else
      {
        cerr << "Too many files provided" << endl;
        return 1;
      }
      fileCount++;
    }
    }
    
    // Checks if the right amount of files are provided
    if (fileCount != 2) {
      cerr << "2 file names are required to proceed further" << endl;
      return 1;
    }
    // Checks to see if user put in the command for both truncate and append
    if (append && truncate)
     {
      cerr << "Cannot use both -a (append) and -t (truncate) at the same time." << endl;
      return 1;
      }
    
      // Checks to see if the source file and destination file are the same
      if (srcFile == destFile) 
      {
      cerr << "Destination file cannot be the same as the source file" << endl;
      return 1;
      }

    // Attempts to open the source file and checks if it can be opened
    int srcFD = open(srcFile.c_str(), O_RDONLY);
    if ( srcFD < 0 ) 
    {
      cerr << "Error opening the source file" << endl;
      return 1;
    }

    int destFD;

    // If user wants to append to the destination file
    if (append == true && truncate == false) 
    {
      destFD = open(destFile.c_str(), O_WRONLY | O_CREAT | O_APPEND, S_IRUSR | S_IWUSR);
    }
    // If user want to truncate the destination file
    else if (truncate == true && append == false) 
    {
      destFD = open(destFile.c_str(), O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR);
    }
    // If user wants to neither truncate or append  to the destination file
    else
    {
      destFD = open(destFile.c_str(), O_WRONLY | O_CREAT| O_EXCL, S_IRUSR | S_IWUSR);
    }
    
    if (destFD < 0) 
    {
      cerr << "Error opening the destination file" << endl;
      close(srcFD);
      return 1;
    }

    char * buffer = new char[bSize]; // Allocates a char array of size bSize

    ssize_t bytesRead;

    // Copies data from source file to destination file using the specified buffer size
    while ((bytesRead = read(srcFD, buffer, bSize)) > 0 )
    {
      ssize_t bytesWrite = write(destFD, buffer, bytesRead);
      if (bytesWrite != bytesRead)  // Checks to see if all bytes were successfully written
      {
        cerr << "Trouble writing contents from source to destination file" << endl;
        close(srcFD);
        close(destFD);
        delete[] buffer;
        return 1;
      }
    }
    if (bytesRead < 0) // Checks to see if there was a reading error
    {
          cerr << "Error reading from source file" << endl;
          close(srcFD);
          close(destFD);
          delete[] buffer;
          return 1;
    }

    // Closes both source and destination files and gets rid of the buffer
    close(srcFD);
    close(destFD);
    delete[] buffer;
  }
