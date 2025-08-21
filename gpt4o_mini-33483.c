//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Function to get RAM usage information
void get_ram_info() {
    FILE *fp;
    char line[256];
    long total_ram = 0, free_ram = 0;

    // Open the /proc/meminfo file
    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        perror("Failed to open /proc/meminfo");
        return;
    }

    // Read the memory information
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "MemTotal:") != NULL) {
            sscanf(line, "MemTotal: %ld kB", &total_ram);
        }
        if (strstr(line, "MemFree:") != NULL) {
            sscanf(line, "MemFree: %ld kB", &free_ram);
        }
        if (total_ram > 0 && free_ram > 0) {
            break;
        }
    }
    fclose(fp);

    // Calculate used RAM
    long used_ram = total_ram - free_ram;
    float used_ram_percent = (float)used_ram / total_ram * 100;

    // Display the cheerful RAM info!
    printf("🎉🎉 RAM Usage Monitor 🎉🎉\n");
    printf("-------------------------------\n");
    printf("Total RAM:        %ld kB\n", total_ram);
    printf("Free RAM:         %ld kB\n", free_ram);
    printf("Used RAM:         %ld kB\n", used_ram);
    printf("Used RAM (%%):    %.2f%%\n", used_ram_percent);
    printf("-------------------------------\n");

    // Cheerful ending message!
    if (used_ram_percent < 50) {
        printf("🌟 Woohoo! Your RAM usage is low! Keep it up! 🌟\n");
    } else if (used_ram_percent < 80) {
        printf("😊 You're doing fine! Just keep an eye on that RAM usage! 😊\n");
    } else {
        printf("😱 Oh no! Your RAM usage is quite high! Time for a cleanup! 😱\n");
    }
}

int main() {
    // Cheerful introduction
    printf("🌈 Welcome to the RAM Usage Monitor! 🌈\n");
    printf("Let's check how much RAM you're using right now!\n\n");

    // Get and display RAM info
    get_ram_info();

    // Sleep for a cheerful break before exit
    printf("\nTaking a short pause to gather more joy! 😄\n");
    sleep(3);
    
    // Goodbye message!
    printf("\nThank you for using the RAM Usage Monitor! Have a wonderful day! ☀️\n");

    return 0;
}