//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define QUEUE_LENGTH 100
#define TIME_INTERVAL 5

typedef struct {
    char name[50];
    int ping; // in ms
    int jitter; // in ms
    int packetLoss; // in percentage
} NetworkDevice;

void initializeDevices(NetworkDevice devices[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(devices[i].name, sizeof(devices[i].name), "Device_%d", i + 1);
        devices[i].ping = rand() % 100; // Random ping from 0 to 99 ms
        devices[i].jitter = rand() % 20; // Random jitter from 0 to 19 ms
        devices[i].packetLoss = rand() % 10; // Random packet loss from 0 to 9%
    }
}

void displayQualityOfService(NetworkDevice devices[], int count) {
    printf("\n--- Network QoS Monitor ---\n");
    printf("%-20s %-10s %-10s %-15s\n", "Device Name", "Ping(ms)", "Jitter(ms)", "Packet Loss(%)");
    printf("------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-10d %-10d %-15d\n", devices[i].name, devices[i].ping, devices[i].jitter, devices[i].packetLoss);
    }
}

void simulateNetworkCondition(NetworkDevice *device) {
    device->ping = rand() % 150; // Increase the max ping
    device->jitter = rand() % 30; // Increase the max jitter
    device->packetLoss = rand() % 20; // Increase the max packet loss
}

void logQualityOfService(NetworkDevice devices[], int count, int iteration) {
    FILE *logFile = fopen("qos_log.txt", "a");
    if (logFile == NULL) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }
    fprintf(logFile, "QoS Log - Iteration %d\n", iteration);
    fprintf(logFile, "%-20s %-10s %-10s %-15s\n", "Device Name", "Ping(ms)", "Jitter(ms)", "Packet Loss(%)");
    for (int i = 0; i < count; i++) {
        fprintf(logFile, "%-20s %-10d %-10d %-15d\n", devices[i].name, devices[i].ping, devices[i].jitter, devices[i].packetLoss);
    }
    fclose(logFile);
}

int main() {
    srand(time(NULL));
    NetworkDevice devices[MAX_DEVICES];
    initializeDevices(devices, MAX_DEVICES);

    int iteration = 0;
    while (1) {
        printf("\n--- Network Quality of Service Monitor - Iteration %d ---\n", ++iteration);
        displayQualityOfService(devices, MAX_DEVICES);
        logQualityOfService(devices, MAX_DEVICES, iteration);

        for (int i = 0; i < MAX_DEVICES; i++) {
            simulateNetworkCondition(&devices[i]);
        }

        printf("\nMonitoring in progress...\n");
        sleep(TIME_INTERVAL);
    }

    return 0;
}