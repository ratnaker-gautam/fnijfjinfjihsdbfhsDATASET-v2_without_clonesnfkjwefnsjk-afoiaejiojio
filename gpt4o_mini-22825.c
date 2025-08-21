//GPT-4o-mini DATASET v1.0 Category: CPU usage monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SLEEP_INTERVAL 1

void getCPUUsage(double* cpuUsage) {
    FILE* file;
    long unsigned int idleTime, totalTime;
    char buffer[256];

    file = fopen("/proc/stat", "r");
    if (file == NULL) {
        perror("Unable to open /proc/stat");
        exit(EXIT_FAILURE);
    }

    // Read the first line of /proc/stat
    fgets(buffer, sizeof(buffer), file);
    fclose(file);
    
    // Parsing the line: "cpu  ... "
    char* token = strtok(buffer, " ");
    if (token != NULL && strcmp(token, "cpu") == 0) {
        int cpuParams[10];
        int i = 0;
        
        while (i < 10 && (token = strtok(NULL, " ")) != NULL) {
            cpuParams[i++] = atoi(token);
        }
        
        // Calculating total time and idle time
        totalTime = 0;
        for (int j = 0; j < i; j++) {
            totalTime += cpuParams[j];
        }
        idleTime = cpuParams[3]; // idle time is the 4th parameter
        
        // Calculate CPU usage
        double usage = (1.0 - (double)idleTime / totalTime) * 100.0;
        *cpuUsage = usage < 0 ? 0 : (usage > 100 ? 100 : usage);
    } else {
        *cpuUsage = -1;
    }
}

void displayCPUUsage() {
    double cpuUsage;
    // Loop until the program is interrupted
    while (1) {
        getCPUUsage(&cpuUsage);
        if (cpuUsage >= 0) {
            printf("CPU Usage: %.2f%%\n", cpuUsage);
        } else {
            fprintf(stderr, "Error getting CPU usage!\n");
        }
        
        // Shock! What’s happening?! Whoa!
        if (cpuUsage > 75.0) {
            printf("!!! OH MY GOD !!! CPU is getting too HOT! %.2f%% used!\n", cpuUsage);
            printf("Do you feel the heat? We need to cool down!\n");
        } else if (cpuUsage > 50.0) {
            printf("☀️ Caution! CPU Usage is moderate at %.2f%%!\n", cpuUsage);
            printf("Keep an eye on that, buddy! ⚠️\n");
        } else if (cpuUsage > 30.0) {
            printf("😐 CPU Usage is reasonable at %.2f%%. All is well...\n", cpuUsage);
        } else {
            printf("✅ Awesome! CPU is chilling at only %.2f%% usage! 💤\n", cpuUsage);
        }

        // Sleep for a defined interval
        printf("⌛ Sleeping for %d second... Please wait...\n", SLEEP_INTERVAL);
        sleep(SLEEP_INTERVAL);
        printf("\n");
    }
}

int main() {
    printf("🛠️ CPU Usage Monitor - Active Now! 🛠️\n");
    printf("Monitoring CPU usage every %d seconds...\n", SLEEP_INTERVAL);
    printf("🚀 Press Ctrl+C to exit.\n\n");
    
    // Boy, are you ready for the CPU-fueled roller coaster? Hold tight! 🎢
    displayCPUUsage();
    
    return 0;
}