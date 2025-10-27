#include "keylogger.h"
#include <iostream>

using namespace std;


int main(int argc, char* argv[]) {

    startKeylogger("test.txt", ALL_KEYLOG);
    return 0;
}