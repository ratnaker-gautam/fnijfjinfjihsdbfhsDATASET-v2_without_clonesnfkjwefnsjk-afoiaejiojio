//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define LINE_LENGTH 256

void display_memory_usage() {
    FILE *fp;
    char line[LINE_LENGTH];
    
    printf("⚡️💥 Welcome to the RAM Usage Monitor! Let's see how your memory is doing! 💥⚡️\n");
    printf("===========================================================\n");
    
    // Open the file that contains system memory information
    fp = fopen("/proc/meminfo", "r");
    if (!fp) {
        perror("Failed to open /proc/meminfo");
        exit(EXIT_FAILURE);
    }
    
    while (fgets(line, sizeof(line), fp)) {
        // Extract and display relevant values
        if (strstr(line, "MemTotal:") || strstr(line, "MemFree:") || strstr(line, "MemAvailable:") || strstr(line, "Buffers:") || strstr(line, "Cached:")) {
            printf("%s", line);
        }
    }

    fclose(fp);
    
    printf("===========================================================\n");
    printf("✨ Remember, if you can see this, you are on the right track! 💪✨\n");
}

void monitor_memory() {
    unsigned long initial_mem, final_mem;
    char command[50];

    // Using 'free' command for a quick overview
    printf("🔍 Monitoring Memory Usage Every 2 Seconds! 🔍\n");
    printf("Press Ctrl+C to exit gracefully!\n");

    while (1) {
        // Capture memory usage into a temporary variable
        system("clear");
        display_memory_usage();
        
        // Use free command to get the memory stats
        FILE *fp = popen("free -m", "r");
        if (fp == NULL) {
            perror("Failed to run command");
            exit(EXIT_FAILURE);
        }

        printf("Memory Usage Overview:\nTo exit this cosmic journey, hit Ctrl + C!\n");
        while (fgets(command, sizeof(command), fp) != NULL) {
            printf("%s", command);
        }
        pclose(fp);
        
        // Wait for 2 seconds before refreshing
        sleep(2);
    }
}

int main() {
    printf("🌟🚀 Welcome to the Ultimate RAM Usage Monitor! 🌟🚀\n");
    printf("Let's keep an eye on how much RAM your system is really using!\n");
    printf("🧠 Ready to unleash the power of memory monitoring! 🧠\n");
    
    monitor_memory();
    
    return 0;
}