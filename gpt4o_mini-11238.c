//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256

// Function to execute a command and capture its output
void executeCommand(const char *command, char *output) {
    FILE *fp;
    if ((fp = popen(command, "r")) == NULL) {
        strcpy(output, "Failed to run command");
        return;
    }

    fgets(output, BUFFER_SIZE, fp);
    pclose(fp);
}

// Function to check CPU load
void checkCpuLoad() {
    char cpuLoad[BUFFER_SIZE];
    executeCommand("top -bn1 | grep 'Cpu(s)' | sed 's/.*, *\\([0-9.]*\\)%* id.*/\\1/' | awk '{print 100 - $1}'", cpuLoad);
    
    float load = atof(cpuLoad);
    printf("CPU Load: %.2f%%\n", load);
    
    if (load > 90) {
        printf("Wow! The CPU is under heavy load! Time for a coffee break!\n");
    } else if (load > 70) {
        printf("Whoa! That's quite a bit! Tread carefully...\n");
    } else {
        printf("All good! Keep on coding!\n");
    }
}

// Function to check memory usage
void checkMemoryUsage() {
    char memUsage[BUFFER_SIZE];
    executeCommand("free | grep Mem | awk '{print $3/$2 * 100.0}'", memUsage);

    float mem = atof(memUsage);
    printf("Memory Usage: %.2f%%\n", mem);
    
    if (mem > 90) {
        printf("Yikes! Memory is almost full! Time to free up some space!\n");
    } else if (mem > 70) {
        printf("Careful now! There’s not much room left!\n");
    } else {
        printf("Memory looks great! Keep going!\n");
    }
}

// Function to check disk space
void checkDiskSpace() {
    char diskSpace[BUFFER_SIZE];
    executeCommand("df -h | grep '^/dev/' | awk '{ print $5 }' | sed 's/%//g'", diskSpace);

    int space = atoi(diskSpace);
    printf("Disk Space Used: %d%%\n", space);
    
    if (space > 90) {
        printf("Oh no! The disk is almost full! What are you storing?!\n");
    } else if (space > 70) {
        printf("Hmm… that’s getting tight in there!\n");
    } else {
        printf("There's plenty of disk space! Let's keep it that way!\n");
    }
}

// Main function
int main() {
    printf("=== Surprise System Status Checker ===\n");

    checkCpuLoad();
    printf("\n");
    
    checkMemoryUsage();
    printf("\n");
    
    checkDiskSpace();
    printf("\n");

    printf("=== End of Surprise Status Check ===\n");
    
    return 0;
}