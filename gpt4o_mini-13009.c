//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DRIVES 10
#define MAX_PARTITIONS 5

typedef struct {
    char name[20];
    int bootTime; // Boot time in milliseconds
} Partition;

typedef struct {
    char name[20];
    Partition partitions[MAX_PARTITIONS];
    int partitionCount;
} StorageDevice;

StorageDevice devices[MAX_DRIVES];
int deviceCount = 0;

void addDevice(const char* name) {
    if (deviceCount < MAX_DRIVES) {
        strncpy(devices[deviceCount].name, name, sizeof(devices[deviceCount].name));
        devices[deviceCount].partitionCount = 0;
        deviceCount++;
    } else {
        printf("Maximum number of devices reached!\n");
    }
}

void addPartition(const char* deviceName, const char* partitionName, int bootTime) {
    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, deviceName) == 0) {
            if (devices[i].partitionCount < MAX_PARTITIONS) {
                strncpy(devices[i].partitions[devices[i].partitionCount].name, partitionName, sizeof(devices[i].partitions[devices[i].partitionCount].name));
                devices[i].partitions[devices[i].partitionCount].bootTime = bootTime;
                devices[i].partitionCount++;
            } else {
                printf("Maximum number of partitions reached for device %s!\n", deviceName);
            }
            return;
        }
    }
    printf("Device %s not found!\n", deviceName);
}

void sortPartitions(StorageDevice* device) {
    for (int i = 0; i < device->partitionCount - 1; i++) {
        for (int j = 0; j < device->partitionCount - i - 1; j++) {
            if (device->partitions[j].bootTime > device->partitions[j + 1].bootTime) {
                // Swap
                Partition temp = device->partitions[j];
                device->partitions[j] = device->partitions[j + 1];
                device->partitions[j + 1] = temp;
            }
        }
    }
}

void displayBootOrder() {
    printf("Boot Order:\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("Device: %s\n", devices[i].name);
        sortPartitions(&devices[i]);
        for (int j = 0; j < devices[i].partitionCount; j++) {
            printf("  Partition: %s - Boot Time: %d ms\n", devices[i].partitions[j].name, devices[i].partitions[j].bootTime);
        }
    }
}

int simulateBootProcess() {
    srand(time(NULL));
    int totalBootTime = 0;
    for (int i = 0; i < deviceCount; i++) {
        printf("Booting device: %s...\n", devices[i].name);
        for (int j = 0; j < devices[i].partitionCount; j++) {
            printf("  Booting partition: %s...\n", devices[i].partitions[j].name);
            int sleepTime = devices[i].partitions[j].bootTime;
            usleep(sleepTime * 1000); // Convert milliseconds to microseconds
            totalBootTime += sleepTime;
            printf("  Finished booting partition in %d ms.\n", sleepTime);
        }
        printf("Finished booting device %s in total %d ms.\n", devices[i].name, totalBootTime);
    }
    return totalBootTime;
}

int main() {
    addDevice("SSD1");
    addPartition("SSD1", "Ubuntu", 500);
    addPartition("SSD1", "Arch", 300);
    addPartition("SSD1", "Fedora", 700);

    addDevice("HDD1");
    addPartition("HDD1", "Windows 10", 1000);
    addPartition("HDD1", "OpenSUSE", 800);

    displayBootOrder();
    int totalBootTime = simulateBootProcess();
    printf("Total Boot Time for all devices: %d ms\n", totalBootTime);

    return 0;
}