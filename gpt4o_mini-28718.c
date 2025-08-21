//GPT-4o-mini DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define BUFFER_SIZE 256
#define INPUT_SIZE 16

void print_process_info(const char *pid) {
    char path[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];
    FILE *status_file;

    // Build the path to the process's status file
    snprintf(path, sizeof(path), "/proc/%s/status", pid);
    
    // Open the status file
    status_file = fopen(path, "r");
    if (status_file) {
        printf("Process ID: %s\n", pid);
        while (fgets(buffer, sizeof(buffer), status_file)) {
            if (strncmp(buffer, "Name:", 5) == 0 || 
                strncmp(buffer, "State:", 6) == 0 || 
                strncmp(buffer, "PID:", 4) == 0 || 
                strncmp(buffer, "Uid:", 4) == 0) {
                printf("%s", buffer);
            }
        }
        printf("\n");
        fclose(status_file);
    } else {
        printf("No such process with PID: %s\n\n", pid);
    }
}

void list_processes() {
    DIR *proc_dir;
    struct dirent *entry;

    // Open the /proc directory
    proc_dir = opendir("/proc");
    if (!proc_dir) {
        perror("Could not open /proc directory");
        return;
    }

    // Loop through each entry in the /proc directory
    while ((entry = readdir(proc_dir)) != NULL) {
        if (entry->d_type == DT_DIR) {
            // Check if the directory name is a number (i.e., a PID)
            if (atoi(entry->d_name) > 0) {
                print_process_info(entry->d_name);
            }
        }
    }
    closedir(proc_dir);
}

int main(void) {
    char input[INPUT_SIZE];

    printf("Simple Process Viewer\n");
    printf("======================\n");

    while (1) {
        printf("Enter 'view' to list processes or 'exit' to quit: ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "view") == 0) {
            list_processes();
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", input);
        }
    }

    printf("Exiting the viewer. Goodbye!\n");
    return 0;
}