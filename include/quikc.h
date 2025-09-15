#ifndef QUIKC_H
#define QUIKC_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define QUIKC_VERSION "1.0.0"
#define MAX_PATH_LENGTH 1024
#define MAX_COMMAND_LENGTH 2048

// Platform detection
#ifdef _WIN32
    #define PLATFORM_WINDOWS
    #define PATH_SEPARATOR "\\"
    #define EXECUTABLE_EXTENSION ".exe"
#else
    #define PLATFORM_UNIX
    #define PATH_SEPARATOR "/"
    #define EXECUTABLE_EXTENSION ""
#endif

// Platform types
typedef enum {
    PLATFORM_UNKNOWN = 0,
    PLATFORM_LINUX,
    PLATFORM_WSL,
    PLATFORM_WINDOWS,
    PLATFORM_MACOS
} platform_type_t;

// Core structures
typedef struct {
    char source_file[MAX_PATH_LENGTH];
    char output_file[MAX_PATH_LENGTH];
    char compiler[64];
    int run_after_compile;
    int verbose;
    int help;
    int version;
} quikc_config_t;

// Function declarations
int parse_arguments(int argc, char *argv[], quikc_config_t *config);
int detect_compiler(char *compiler_path);
int compile_file(const quikc_config_t *config);
int run_executable(const char *executable_path);
void print_help(const char *program_name);
void print_version(void);
int file_exists(const char *filename);

// Platform detection
platform_type_t detect_platform(void);
const char* get_platform_name(platform_type_t platform);
int is_wsl(void);
void test_platform_detection(void);

#endif // QUIKC_H