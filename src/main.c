#include "quikc.h"

int main(int argc, char *argv[]) {
    quikc_config_t config = {0};
    
    // Set defaults
    config.run_after_compile = 1;
    strcpy(config.compiler, "gcc");
    
    // Parse command line arguments
    if (parse_arguments(argc, argv, &config) != 0) {
        return 1;
    }
    
    // Handle help and version flags
    if (config.help) {
        print_help(argv[0]);
        return 0;
    }
    
    if (config.version) {
        print_version();
        return 0;
    }
    
    // Validate source file
    if (strlen(config.source_file) == 0) {
        fprintf(stderr, "Error: No source file specified\n");
        print_help(argv[0]);
        return 1;
    }
    
    if (!file_exists(config.source_file)) {
        fprintf(stderr, "Error: Source file '%s' not found\n", config.source_file);
        return 1;
    }
    
    // Detect compiler if not specified
    if (detect_compiler(config.compiler) != 0) {
        fprintf(stderr, "Error: No suitable C compiler found\n");
        return 1;
    }
    
    if (config.verbose) {
        platform_type_t platform = detect_platform();
        printf("Platform: %s\n", get_platform_name(platform));
        printf("Using compiler: %s\n", config.compiler);
        printf("Source file: %s\n", config.source_file);
    }
    
    // Compile the source file
    if (compile_file(&config) != 0) {
        fprintf(stderr, "Compilation failed\n");
        return 1;
    }
    
    printf("Compilation successful!\n");
    
    // Run the executable if requested
    if (config.run_after_compile) {
        printf("Running program...\n");
        printf("--- Output ---\n");
        
        int result = run_executable(config.output_file);
        
        printf("--- End Output ---\n");
        printf("Program exited with code: %d\n", result);
    }
    
    return 0;
}