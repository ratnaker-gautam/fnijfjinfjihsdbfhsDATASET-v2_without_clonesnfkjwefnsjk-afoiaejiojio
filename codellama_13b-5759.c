//Code Llama-13B DATASET v1.0 Category: RAM usage monitor ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    // Declare variables
    int i, j;
    int ram_usage = 0;
    char ram_usage_str[100];

    // Print the header
    printf("RAM Usage Monitor\n");

    // Get the current RAM usage
    ram_usage = get_ram_usage();

    // Convert the RAM usage to a string
    sprintf(ram_usage_str, "%d", ram_usage);

    // Print the RAM usage
    printf("RAM Usage: %s%%\n", ram_usage_str);

    // Check if the RAM usage is high
    if (ram_usage > 80) {
        // Print a message
        printf("Warning: RAM usage is high!\n");
    }

    // Check if the RAM usage is critical
    if (ram_usage > 90) {
        // Print a message
        printf("Critical: RAM usage is critical!\n");
    }

    // Check if the RAM usage is normal
    if (ram_usage <= 80) {
        // Print a message
        printf("Normal: RAM usage is normal.\n");
    }

    // Print the footer
    printf("\nRAM Usage Monitor\n");

    return 0;
}

int get_ram_usage() {
    // Declare variables
    int i, j;
    int ram_usage = 0;

    // Calculate the RAM usage
    for (i = 0; i < 1000000; i++) {
        for (j = 0; j < 1000000; j++) {
            ram_usage += i * j;
        }
    }

    return ram_usage;
}