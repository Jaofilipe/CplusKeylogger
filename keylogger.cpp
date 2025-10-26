#include <iostream>
#include <fstream>

#include <Windows.h>

#include <vector>
#include <string>

using namespace std;


void saveKeys(UCHAR OutChar){

  // Create and open a text file
  fstream MyFile("filename.txt", fstream::in | fstream::out | fstream::app);

  // Write to the file
  MyFile << OutChar;
  
  // Close the file
  MyFile.close();

}



LRESULT CALLBACK LoggerKeyboardProc(
   int    nCode,
   WPARAM wParam,
   LPARAM lParam
){




return CallNextHookEx(NULL,nCode,wParam, lParam);
}


int main() {

    HHOOK KbdHook = SetWindowsHookExW( WH_KEYBOARD_LL,  LoggerKeyboardProc, NULL, 0);
    if (KbdHook == NULL )
    {
        std::cout << "Fail NULL" << std::endl;
    } else {
        std::cout << "Success over 1" << std::endl;
    }
    
    saveKeys('Q');
} 
 