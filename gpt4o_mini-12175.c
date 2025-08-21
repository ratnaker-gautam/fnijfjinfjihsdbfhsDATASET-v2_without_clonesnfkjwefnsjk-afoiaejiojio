//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOT_OPTIONS 10
#define OPTION_LENGTH 50
#define CONFIG_FILE "boot_config.txt"

typedef struct BootOption {
    char name[OPTION_LENGTH];
    char path[OPTION_LENGTH];
    time_t last_modified;
} BootOption;

void load_boot_options(BootOption options[], int *count) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (file == NULL) {
        perror("Failed to open configuration file");
        exit(EXIT_FAILURE);
    }

    *count = 0;
    while (*count < MAX_BOOT_OPTIONS && fscanf(file, "%49s %49s %ld\n", 
            options[*count].name, options[*count].path, &options[*count].last_modified) == 3) {
        (*count)++;
    }

    fclose(file);
}

void display_boot_options(BootOption options[], int count) {
    printf("Available Boot Options:\n");
    for (int i = 0; i < count; i++) {
        printf("%d: %s\n", i + 1, options[i].name);
    }
}

void optimize_boot_options(BootOption options[], int *count) {
    for (int i = 0; i < *count; i++) {
        // Simple optimization heuristic: Remove outdated boot options
        time_t current_time = time(NULL);
        if (difftime(current_time, options[i].last_modified) > 604800) { // 1 week
            printf("Removing outdated boot option: %s\n", options[i].name);
            for (int j = i; j < *count - 1; j++) {
                options[j] = options[j + 1];
            }
            (*count)--;
            i--; // Recheck the current index
        }
    }
}

void run_boot_option(const BootOption *option) {
    printf("Booting from: %s\n", option->path);
    // Simulate boot process
    sleep(1);
    printf("Boot completed for %s\n", option->name);
}

int main() {
    BootOption options[MAX_BOOT_OPTIONS];
    int count = 0;

    load_boot_options(options, &count);
    
    optimize_boot_options(options, &count);

    if (count == 0) {
        printf("No valid boot options available.\n");
        return EXIT_FAILURE;
    }

    display_boot_options(options, count);

    int choice;
    printf("Select a boot option (1 to %d): ", count);
    scanf("%d", &choice);

    if (choice < 1 || choice > count) {
        printf("Invalid selection!\n");
        return EXIT_FAILURE;
    }

    run_boot_option(&options[choice - 1]);

    return EXIT_SUCCESS;
}