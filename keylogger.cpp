#include <iostream>
#include <fstream>

#include <Windows.h>

#include <vector>
#include <string>


#define DEBUG 1
#define KEYBOARDHOOK 1
#define MOUSEHOOK 1


using namespace std;


void saveKeys(std::string keyInfo, BOOL Press){

  // Create and open a text file
  fstream MyFile("filename.txt", fstream::in | fstream::out | fstream::app);

  // Write to the file
  MyFile <<"[" + keyInfo + (Press==0?"-Up":"-Dn") + "]";
  
  // Close the file
  MyFile.close();

}

        
#if KEYBOARDHOOK
LRESULT CALLBACK LoggerKeyboardProc(
   int    nCode,
   WPARAM wParam,
   LPARAM lParam
){
    bool pressed = 0;
    KBDLLHOOKSTRUCT* keyData;

    if (nCode == 0)  //check that the inout is a keystroke to be processed
    {
        keyData = (KBDLLHOOKSTRUCT*) lParam;

        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) //check keydown press event
        {
            pressed = 1;
        }
        #if DEBUG
            std::cout << "Keycode:   ";
            std::cout << keyData->vkCode << std::endl;
        #endif
        
        switch (keyData->vkCode)
        {
        case VK_LBUTTON :
            saveKeys("LMouse", pressed);
            break;      
        case VK_RBUTTON :
            saveKeys("RMouse", pressed);
            break;  
        case VK_CANCEL :
            saveKeys("Cancel", pressed);
            break;  
        case VK_MBUTTON:
            saveKeys("MidMouse", pressed);
            break;  
        case VK_XBUTTON1:
            saveKeys("XBut1", pressed);
            break;
        case VK_XBUTTON2:
            saveKeys("XBut2", pressed);
            break;

        case VK_BACK:
            saveKeys("BckSpc", pressed);
            break;  

        case VK_SHIFT:
        case VK_LSHIFT:
        case VK_RSHIFT:
            saveKeys("Shift", pressed);
            break;

        case VK_CONTROL:
        case VK_LCONTROL:
        case VK_RCONTROL:
            saveKeys("Ctrl", pressed);
            break;

        case VK_MENU:
        case VK_LMENU:
        case VK_RMENU:
            saveKeys("Alt", pressed);
            break;
        case VK_NUMLOCK:
            saveKeys("NumLck", pressed);
            break;
        case VK_SCROLL:
            saveKeys("ScrLck", pressed);
            break;
        case VK_LWIN:
        case VK_RWIN:
            saveKeys("Win", pressed);
            break;
        case VK_APPS:
            saveKeys("Apps", pressed);
            break;

        case VK_F1 : 
            saveKeys("F1", pressed);
            break;
        case VK_F2 : 
            saveKeys("F2", pressed);
            break;
        case VK_F3 : 
            saveKeys("F3", pressed);
            break;
        case VK_F4 : 
            saveKeys("F4", pressed);
            break;
        case VK_F5 : 
            saveKeys("F5", pressed);
            break;
        case VK_F6 : 
            saveKeys("F6", pressed);
            break;
        case VK_F7 : 
            saveKeys("F7", pressed);
            break;
        case VK_F8 : 
            saveKeys("F8", pressed);
            break;
        case VK_F9 : 
            saveKeys("F9", pressed);
            break;
        case VK_F10 : 
            saveKeys("F10", pressed);
            break;
        case VK_F11 : 
            saveKeys("F11", pressed);
            break;
        case VK_F12 : 
            saveKeys("F12", pressed);
            break;
        case VK_F13 : 
            saveKeys("F13", pressed);
            break;
        case VK_F14 : 
            saveKeys("F14", pressed);
            break;
        case VK_F15 : 
            saveKeys("F15", pressed);
            break;
        case VK_F16 : 
            saveKeys("F16", pressed);
            break;
        case VK_F17 : 
            saveKeys("F17", pressed);
            break;
        case VK_F18 : 
            saveKeys("F18", pressed);
            break;
        case VK_F19 : 
            saveKeys("F19", pressed);
            break;
        case VK_F20 : 
            saveKeys("F20", pressed);
            break;
        case VK_F21 : 
            saveKeys("F1", pressed);
            break;
        case VK_F22 : 
            saveKeys("F1", pressed);
            break;
        case VK_F23 : 
            saveKeys("F1", pressed);
            break;
        case VK_F24 : 
            saveKeys("F1", pressed);
            break;


        default:
            break;
        }



    }
        
return CallNextHookEx(NULL, nCode, wParam, lParam);
}
#endif

#if MOUSEHOOK
LRESULT CALLBACK LoggerMouseProc(
   int    nCode,
   WPARAM wParam,
   LPARAM lParam
){
    MSLLHOOKSTRUCT * mouseData;

    if (nCode == 0)
    {
        mouseData = (MSLLHOOKSTRUCT*)lParam;
        
        switch (wParam)
        {
        case WM_MOUSEWHEEL:
#if DEBUG
            std::cout << "Scrolling :  ";
            std::cout << (INT16) (mouseData->mouseData >> 16 ) << std::endl;
#endif
            if (((INT16) (mouseData->mouseData >> 16 )) > (INT16)0)
                {
                saveKeys("MouseWhl", 0);
                } else {
                    saveKeys("MouseWhl", 1);
                }
            break;
        case  WM_LBUTTONDOWN:
            saveKeys("LMouse", 1);
            break;
        case WM_LBUTTONUP:
            saveKeys("LMouse", 0);
            break;
        case WM_MOUSEMOVE:
            break;

        case WM_RBUTTONDOWN :
            saveKeys("RMouse", 1);
            break;
        case WM_RBUTTONUP:
            saveKeys("RMouse", 0);
            break;

        case WM_XBUTTONDOWN:
        case WM_NCXBUTTONDOWN:
            saveKeys("XMouse", 1);
            break;
        case  WM_XBUTTONUP:
        case WM_NCXBUTTONUP:
            saveKeys("XMouse", 0);
            break;
        
        case WM_XBUTTONDBLCLK:
        case WM_NCXBUTTONDBLCLK:
            saveKeys("DblXMouse", 0);
            break;

            default:
            break;
        }
    }
    
    return CallNextHookEx(NULL,nCode,wParam, lParam);
}
#endif

int main() {

#if KEYBOARDHOOK
    HHOOK keyboardHookHandle;
#endif

#if MOUSEHOOK
    HHOOK mouseHookHandle;
#endif

#if KEYBOARDHOOK
    keyboardHookHandle = SetWindowsHookEx( WH_KEYBOARD_LL,  LoggerKeyboardProc, NULL, 0);
    if (keyboardHookHandle == NULL )
    {
    #if DEBUG
            std::cout << "kbd Fail NULL" << std::endl;
    #endif
        return -1;

    } 
    #if DEBUG
        std::cout << "kbd Success over 1" << std::endl;
    #endif
#endif

#if MOUSEHOOK
    mouseHookHandle = SetWindowsHookEx(WH_MOUSE_LL, LoggerMouseProc, NULL, 0);
    if (mouseHookHandle == NULL )
    {
        #if DEBUG
            std::cout << "mouse Fail NULL" << std::endl;
        #endif
        return -1;

    } 
    #if DEBUG
        std::cout << "mouse Success over 1" << std::endl;
    #endif
#endif

    MSG msg;
    BOOL bRet;

    while ((bRet = GetMessage(&msg, (HWND) NULL, 0, 0)) != 0) 
    {
        if (bRet == -1)
        {
            // handle the error and possibly exit
        }
        else
        { 
            TranslateMessage(&msg); 
            DispatchMessage(&msg); 
        } 
    }

#if KEYBOARDHOOK
    UnhookWindowsHookEx(keyboardHookHandle);
#endif
#if MOUSEHOOK
    UnhookWindowsHookEx(mouseHookHandle);
#endif

    return 0;
} 
 