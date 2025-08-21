//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_RAM 100 // Assuming 100 MB for simplified representation
#define RAM_READ_INTERVAL 1 // Check RAM every 1 second

void display_ram_usage(double used_ram) {
    // Clear the console for refreshing the display
    printf("\033[H\033[J"); // ANSI escape code to clear the terminal
    printf("🚀 RAM Usage Monitor 🚀\n");
    printf("-------------------------\n");
    printf("Max RAM: %d MB\n", MAX_RAM);
    printf("Used RAM: %.2f MB\n", used_ram);
    printf("Free RAM: %.2f MB\n", MAX_RAM - used_ram);
    printf("-------------------------\n");
    
    // Creating a simple bar chart for visual appeal
    printf("RAM Usage Visualization:\n[");
    int bar_length = (int)(used_ram / MAX_RAM * 50);
    for (int i = 0; i < 50; i++) {
        if (i < bar_length) {
            printf("█"); // Filled part
        } else {
            printf(" "); // Empty part
        }
    }
    printf("]\n");
}

double get_memory_usage() {
    // Returning a simulated used memory value for the demonstration
    // This is a mock function and should ideally use system calls
    return (rand() % (MAX_RAM * 10)) / 10.0; // Random used RAM from 0 to MAX_RAM
}

int main() {
    printf("Welcome to the Exciting RAM Usage Monitor!\n");
    printf("We'll keep an eye on your system's memory like never before!\n\n");
    
    // Seeding the random number generator
    srand(time(NULL));
    
    // Continuous monitoring of RAM usage
    while (1) {
        double used_ram = get_memory_usage();
        display_ram_usage(used_ram);
        
        sleep(RAM_READ_INTERVAL); // Wait for the defined interval
    }

    return 0;
}