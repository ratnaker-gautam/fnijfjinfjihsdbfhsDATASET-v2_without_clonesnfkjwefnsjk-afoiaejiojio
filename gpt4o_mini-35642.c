//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10

typedef struct {
    char name[20];
    int bootTime; // in milliseconds
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(const char *name, int bootTime) {
    if (deviceCount < MAX_DEVICES) {
        strncpy(devices[deviceCount].name, name, 20);
        devices[deviceCount].bootTime = bootTime;
        deviceCount++;
    } else {
        printf("Device limit reached, cannot add more devices.\n");
    }
}

void sortDevices() {
    for (int i = 0; i < deviceCount - 1; i++) {
        for (int j = i + 1; j < deviceCount; j++) {
            if (devices[i].bootTime > devices[j].bootTime) {
                Device temp = devices[i];
                devices[i] = devices[j];
                devices[j] = temp;
            }
        }
    }
}

void optimizeBootOrder() {
    printf("Optimizing boot order...\n");
    sortDevices();
}

void simulateBootProcess() {
    for (int i = 0; i < deviceCount; i++) {
        printf("Booting %s... ", devices[i].name);
        usleep(devices[i].bootTime * 1000); // Converting ms to µs
        printf("Done.\n");
    }
}

void reportBootTimes() {
    printf("\nBoot Time Report:\n");
    printf("Device name\tBoot Time (ms)\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("%s\t\t%d\n", devices[i].name, devices[i].bootTime);
    }
}

void logBootTimeToFile(const char *filename) {
    int fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd == -1) {
        perror("Failed to open log file");
        return;
    }
    
    dprintf(fd, "Boot Time Log - %s\n", ctime(&(time_t){time(NULL)}));
    dprintf(fd, "Device name\tBoot Time (ms)\n");
    dprintf(fd, "-----------------------------------\n");
    
    for (int i = 0; i < deviceCount; i++) {
        dprintf(fd, "%s\t\t%d\n", devices[i].name, devices[i].bootTime);
    }
    
    close(fd);
}

int main() {
    addDevice("SSD", 200);
    addDevice("HDD", 800);
    addDevice("USB Drive", 600);
    addDevice("Network Boot", 400);
    addDevice("Optical Drive", 1000);

    optimizeBootOrder();
    simulateBootProcess();
    reportBootTimes();
    
    logBootTimeToFile("boot_time_log.txt");
    
    printf("Boot time log has been saved to boot_time_log.txt\n");
    
    return 0;
}