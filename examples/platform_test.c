#include <stdio.h>

int main() {
    printf("Platform Test Program\n");
    printf("This program tests cross-platform compilation.\n");
    
#ifdef _WIN32
    printf("Compiled on: Windows\n");
#elif __linux__
    printf("Compiled on: Linux\n");
#elif __APPLE__
    printf("Compiled on: macOS\n");
#else
    printf("Compiled on: Unknown platform\n");
#endif
    
    return 0;
}