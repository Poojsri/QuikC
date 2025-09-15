#include "quikc.h"

platform_type_t detect_platform(void) {
#ifdef _WIN32
    // Check if running under WSL
    if (is_wsl()) {
        return PLATFORM_WSL;
    }
    return PLATFORM_WINDOWS;
#elif __linux__
    return PLATFORM_LINUX;
#elif __APPLE__
    return PLATFORM_MACOS;
#else
    return PLATFORM_UNKNOWN;
#endif
}

const char* get_platform_name(platform_type_t platform) {
    switch (platform) {
        case PLATFORM_LINUX:   return "Linux";
        case PLATFORM_WSL:     return "WSL";
        case PLATFORM_WINDOWS: return "Windows";
        case PLATFORM_MACOS:   return "macOS";
        default:               return "Unknown";
    }
}

int is_wsl(void) {
#ifdef _WIN32
    return 0; // Native Windows
#else
    // Check for WSL environment variable
    if (getenv("WSL_DISTRO_NAME") != NULL) {
        return 1;
    }
    
    // Check /proc/version for WSL signature
    FILE *file = fopen("/proc/version", "r");
    if (file) {
        char buffer[256];
        if (fgets(buffer, sizeof(buffer), file)) {
            fclose(file);
            // Look for WSL or Microsoft in version string
            if (strstr(buffer, "WSL") || strstr(buffer, "Microsoft")) {
                return 1;
            }
        } else {
            fclose(file);
        }
    }
#endif
    return 0;
}

void test_platform_detection(void) {
    platform_type_t platform = detect_platform();
    
    printf("Platform Detection Test:\n");
    printf("Detected: %s\n", get_platform_name(platform));
    
#ifdef _WIN32
    printf("Compile-time: Windows\n");
#elif __linux__
    printf("Compile-time: Linux\n");
#elif __APPLE__
    printf("Compile-time: macOS\n");
#else
    printf("Compile-time: Unknown\n");
#endif
    
    printf("WSL Check: %s\n", is_wsl() ? "Yes" : "No");
    
    // Environment info
    const char *wsl_distro = getenv("WSL_DISTRO_NAME");
    if (wsl_distro) {
        printf("WSL Distro: %s\n", wsl_distro);
    }
}