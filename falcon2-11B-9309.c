//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void analyze_log(char* log_file) {
    FILE* log_file_ptr;
    char line[100];
    int total_lines = 0;
    int num_errors = 0;
    int num_warnings = 0;
    int num_info = 0;
    int num_debug = 0;
    
    log_file_ptr = fopen(log_file, "r");
    if (log_file_ptr == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
    
    while (fgets(line, sizeof(line), log_file_ptr)!= NULL) {
        total_lines++;
        if (strstr(line, "Error")!= NULL) {
            num_errors++;
        } else if (strstr(line, "Warning")!= NULL) {
            num_warnings++;
        } else if (strstr(line, "Info")!= NULL) {
            num_info++;
        } else if (strstr(line, "Debug")!= NULL) {
            num_debug++;
        }
    }
    
    fclose(log_file_ptr);
    printf("Total lines: %d\n", total_lines);
    printf("Number of errors: %d\n", num_errors);
    printf("Number of warnings: %d\n", num_warnings);
    printf("Number of info messages: %d\n", num_info);
    printf("Number of debug messages: %d\n", num_debug);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }
    
    analyze_log(argv[1]);
    
    return 0;
}