#include "quikc.h"

int detect_compiler(char *compiler_path) {
    platform_type_t platform = detect_platform();
    const char **compilers_to_use;
    
    // Platform-specific compiler lists
    const char *unix_compilers[] = {"gcc", "clang", "cc", NULL};
    const char *win_compilers[] = {"gcc.exe", "clang.exe", "cl.exe", NULL};
    
    switch (platform) {
        case PLATFORM_WINDOWS:
            compilers_to_use = win_compilers;
            break;
        case PLATFORM_LINUX:
        case PLATFORM_WSL:
        case PLATFORM_MACOS:
        default:
            compilers_to_use = unix_compilers;
            break;
    }
    
    // If compiler is already specified and exists, use it
    if (strlen(compiler_path) > 0) {
        char test_cmd[MAX_COMMAND_LENGTH];
        snprintf(test_cmd, sizeof(test_cmd), "%s --version >nul 2>&1", compiler_path);
        
#ifdef PLATFORM_UNIX
        snprintf(test_cmd, sizeof(test_cmd), "%s --version >/dev/null 2>&1", compiler_path);
#endif
        
        if (system(test_cmd) == 0) {
            return 0;
        }
    }
    
    // Try to find a working compiler
    for (int i = 0; compilers_to_use[i] != NULL; i++) {
        char test_cmd[MAX_COMMAND_LENGTH];
        
        // Special handling for MSVC
        if (strcmp(compilers_to_use[i], "cl.exe") == 0) {
#ifdef PLATFORM_WINDOWS
            snprintf(test_cmd, sizeof(test_cmd), "cl >nul 2>&1");
#endif
        } else {
#ifdef PLATFORM_WINDOWS
            snprintf(test_cmd, sizeof(test_cmd), "%s --version >nul 2>&1", compilers_to_use[i]);
#else
            snprintf(test_cmd, sizeof(test_cmd), "%s --version >/dev/null 2>&1", compilers_to_use[i]);
#endif
        }
        
        if (system(test_cmd) == 0) {
            strcpy(compiler_path, compilers_to_use[i]);
            return 0;
        }
    }
    
    return 1; // No compiler found
}

int compile_file(const quikc_config_t *config) {
    char compile_cmd[MAX_COMMAND_LENGTH];
    
    // Handle MSVC differently
    if (strcmp(config->compiler, "cl.exe") == 0) {
        snprintf(compile_cmd, sizeof(compile_cmd), 
                 "cl /nologo \"%s\" /Fe:\"%s\"",
                 config->source_file,
                 config->output_file);
    } else {
        snprintf(compile_cmd, sizeof(compile_cmd), 
                 "%s -Wall -std=c99 \"%s\" -o \"%s\"",
                 config->compiler,
                 config->source_file,
                 config->output_file);
    }
    
    if (config->verbose) {
        printf("Executing: %s\n", compile_cmd);
    }
    
    int result = system(compile_cmd);
    return result;
}

int run_executable(const char *executable_path) {
    char run_cmd[MAX_COMMAND_LENGTH];
    
#ifdef PLATFORM_WINDOWS
    snprintf(run_cmd, sizeof(run_cmd), "\"%s\"", executable_path);
#else
    snprintf(run_cmd, sizeof(run_cmd), "./%s", executable_path);
#endif
    
    return system(run_cmd);
}