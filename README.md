# CplusKeylogger

A small C++ educational project that demonstrates how to capture keyboard and mouse events on Windows using hooks and callbacks.

This repository is intended for learning and experimentation only. Do not use it to record input from people without their explicit consent.

## Tools used:
### IDE: 
* VS Code with all C++ extensions (https://code.visualstudio.com/docs/languages/cpp)
### Toolchain: 
* MinGW (https://code.visualstudio.com/docs/cpp/config-mingw)
  
## Project Definition
### Scope of the project:
* Learn how Windows allows the creation of Hooks and callbacks
* Learn how callbacks are generated from keypresses of a keyboard 
* ""  ""                            from a mouse
* Be able to diferentiate said events through simple code 
* Create a generic function to handle said data

### Out of Scope:
* Optimization of code
* Sending data via networking
* Figure out any mismatch between VK_Codes and actual "key values" from windows API's

## Ethics and legal note

Depending where you live Keylogging can be illegal. Only run and test this code on machines and accounts where you have explicit permission to do so. Do not use this code to capture keystrokes or input from other people without informed consent. 
The author is not responsible for the misuse of this code.
