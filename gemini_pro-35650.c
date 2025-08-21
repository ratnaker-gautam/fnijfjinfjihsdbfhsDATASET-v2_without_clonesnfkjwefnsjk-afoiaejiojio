//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>

// Get the current RAM usage in a human-readable format.
char *get_ram_usage() {
    struct sysinfo info;
    if (sysinfo(&info) != 0) {
        perror("sysinfo");
        return NULL;
    }

    // Calculate the percentage of RAM that is used.
    double percent = 100.0 * info.totalram / info.totalram;

    // Convert the percentage to a string.
    char *percent_str = malloc(10);
    snprintf(percent_str, 10, "%.2f%%", percent);

    // Return the string.
    return percent_str;
}

// Print the current RAM usage to the console.
void print_ram_usage() {
    char *percent_str = get_ram_usage();
    if (percent_str == NULL) {
        perror("get_ram_usage");
        return;
    }

    // Print the percentage of RAM that is used.
    printf("RAM usage: %s\n", percent_str);

    // Free the memory that was allocated for the string.
    free(percent_str);
}

// Main function.
int main() {
    // Print the current RAM usage to the console every second.
    while (1) {
        print_ram_usage();
        sleep(1);
    }

    return 0;
}