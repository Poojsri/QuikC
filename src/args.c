#include "quikc.h"

int parse_arguments(int argc, char *argv[], quikc_config_t *config) {
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0) {
            config->help = 1;
        }
        else if (strcmp(argv[i], "--version") == 0 || strcmp(argv[i], "-v") == 0) {
            config->version = 1;
        }
        else if (strcmp(argv[i], "--verbose") == 0) {
            config->verbose = 1;
        }
        else if (strcmp(argv[i], "--test-platform") == 0) {
            test_platform_detection();
            exit(0);
        }
        else if (strcmp(argv[i], "--no-run") == 0) {
            config->run_after_compile = 0;
        }
        else if (strcmp(argv[i], "--compiler") == 0 || strcmp(argv[i], "-c") == 0) {
            if (i + 1 < argc) {
                strcpy(config->compiler, argv[++i]);
            } else {
                fprintf(stderr, "Error: --compiler requires an argument\n");
                return 1;
            }
        }
        else if (strcmp(argv[i], "--output") == 0 || strcmp(argv[i], "-o") == 0) {
            if (i + 1 < argc) {
                strcpy(config->output_file, argv[++i]);
            } else {
                fprintf(stderr, "Error: --output requires an argument\n");
                return 1;
            }
        }
        else if (argv[i][0] != '-') {
            // Source file
            strcpy(config->source_file, argv[i]);
        }
        else {
            fprintf(stderr, "Error: Unknown option '%s'\n", argv[i]);
            return 1;
        }
    }
    
    // Generate output filename if not specified
    if (strlen(config->output_file) == 0 && strlen(config->source_file) > 0) {
        char *dot = strrchr(config->source_file, '.');
        if (dot) {
            size_t base_len = dot - config->source_file;
            strncpy(config->output_file, config->source_file, base_len);
            config->output_file[base_len] = '\0';
        } else {
            strcpy(config->output_file, config->source_file);
        }
        strcat(config->output_file, EXECUTABLE_EXTENSION);
    }
    
    return 0;
}

void print_help(const char *program_name) {
    printf("\n");
    printf(" ██████╗ ██╗   ██╗██╗██╗  ██╗ ██████╗\n");
    printf("██╔═══██╗██║   ██║██║██║ ██╔╝██╔════╝\n");
    printf("██║   ██║██║   ██║██║█████╔╝ ██║     \n");
    printf("██║▄▄ ██║██║   ██║██║██╔═██╗ ██║     \n");
    printf("╚██████╔╝╚██████╔╝██║██║  ██╗╚██████╗\n");
    printf(" ╚══▀▀═╝  ╚═════╝ ╚═╝╚═╝  ╚═╝ ╚═════╝\n");
    printf("\nQuikC v%s - One command. Any platform. Pure C.\n\n", QUIKC_VERSION);
    printf("Usage: %s [options] <source_file>\n\n", program_name);
    printf("Options:\n");
    printf("  -h, --help        Show this help message\n");
    printf("  -v, --version     Show version information\n");
    printf("  -c, --compiler    Specify compiler (default: gcc)\n");
    printf("  -o, --output      Specify output executable name\n");
    printf("  --no-run          Compile only, don't run\n");
    printf("  --verbose         Enable verbose output\n");
    printf("  --test-platform   Test platform detection\n\n");
    printf("Examples:\n");
    printf("  %s hello.c                 # Compile and run hello.c\n", program_name);
    printf("  %s --no-run test.c         # Compile test.c only\n", program_name);
    printf("  %s -c clang -o app main.c  # Use clang, output as 'app'\n", program_name);
}

void print_version(void) {
    printf("QuikC v%s\n", QUIKC_VERSION);
    printf("🚀 Cross-platform C compilation made simple\n");
    printf("❤️  Open source • MIT Licensed\n");
}