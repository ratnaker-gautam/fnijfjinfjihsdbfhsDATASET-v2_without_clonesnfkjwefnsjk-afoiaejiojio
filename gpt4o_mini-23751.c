//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

#define MAX_BOOT_OPTIONS 10
#define OPTION_NAME_LENGTH 50

typedef struct {
    char name[OPTION_NAME_LENGTH];
    int priority;
    bool enabled;
} BootOption;

BootOption boot_options[MAX_BOOT_OPTIONS];
int option_count = 0;

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nExiting Boot Optimizer. Any unsaved changes will be lost.\n");
        exit(0);
    }
}

void add_option(const char* name, int priority, bool enabled) {
    if (option_count >= MAX_BOOT_OPTIONS) {
        printf("Maximum boot options reached. Cannot add more.\n");
        return;
    }
    strncpy(boot_options[option_count].name, name, OPTION_NAME_LENGTH - 1);
    boot_options[option_count].name[OPTION_NAME_LENGTH - 1] = '\0';
    boot_options[option_count].priority = priority;
    boot_options[option_count].enabled = enabled;
    option_count++;
}

void list_options() {
    printf("\nCurrent Boot Options:\n");
    for (int i = 0; i < option_count; i++) {
        printf("%d. %s (Priority: %d) - %s\n", 
            i + 1, 
            boot_options[i].name, 
            boot_options[i].priority, 
            boot_options[i].enabled ? "Enabled" : "Disabled");
    }
}

void sort_options_by_priority() {
    for (int i = 0; i < option_count - 1; i++) {
        for (int j = i + 1; j < option_count; j++) {
            if (boot_options[i].priority < boot_options[j].priority) {
                BootOption temp = boot_options[i];
                boot_options[i] = boot_options[j];
                boot_options[j] = temp;
            }
        }
    }
}

void optimize_boot_process() {
    printf("\nOptimizing Boot Process...\n");
    sort_options_by_priority();
    printf("Boot options sorted by priority. Enabled options will be prioritized during boot.\n");
}

void save_options_to_file(const char* filename) {
    FILE* file = fopen(filename, "w");
    if (!file) {
        perror("Error opening file for writing");
        return;
    }
    for (int i = 0; i < option_count; i++) {
        fprintf(file, "%s %d %d\n", 
                boot_options[i].name, 
                boot_options[i].priority, 
                boot_options[i].enabled);
    }
    fclose(file);
    printf("Boot options saved to %s\n", filename);
}

void load_options_from_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file for reading");
        return;
    }
    char name[OPTION_NAME_LENGTH];
    int priority;
    int enabled;
    while (fscanf(file, "%s %d %d", name, &priority, &enabled) == 3) {
        add_option(name, priority, (bool)enabled);
    }
    fclose(file);
    printf("Boot options loaded from %s\n", filename);
}

int main() {
    signal(SIGINT, signal_handler);

    // Example Boot Options
    add_option("Ubuntu", 1, true);
    add_option("Windows", 3, true);
    add_option("Recovery", 2, false);
  
    bool running = true;
    while (running) {
        printf("\nBoot Optimizer Menu:\n");
        printf("1. List Boot Options\n");
        printf("2. Optimize Boot Process\n");
        printf("3. Save Boot Options\n");
        printf("4. Load Boot Options\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                list_options();
                break;
            case 2:
                optimize_boot_process();
                break;
            case 3: {
                char filename[100];
                printf("Enter filename to save options: ");
                scanf("%s", filename);
                save_options_to_file(filename);
                break;
            }
            case 4: {
                char filename[100];
                printf("Enter filename to load options: ");
                scanf("%s", filename);
                load_options_from_file(filename);
                break;
            }
            case 5:
                running = false;
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    printf("Boot Optimizer closed.\n");
    return 0;
}