//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DATA_SIZE 1024

typedef struct {
    char data[MAX_DATA_SIZE];
    int size;
} DataPacket;

typedef struct {
    int id;
    int priority;
    DataPacket data;
} QoSData;

int main() {
    srand(time(NULL));

    // Initialize QoS data
    QoSData qosData[10];
    for (int i = 0; i < 10; i++) {
        qosData[i].id = i;
        qosData[i].priority = rand() % 10;
        qosData[i].data.size = rand() % MAX_DATA_SIZE;
        for (int j = 0; j < qosData[i].data.size; j++) {
            qosData[i].data.data[j] = rand() % 256;
        }
    }

    // Simulate network transmission
    for (int i = 0; i < 10; i++) {
        printf("Transmitting data for QoS ID %d with priority %d and size %d bytes...\n", qosData[i].id, qosData[i].priority, qosData[i].data.size);
        fflush(stdout);
        usleep(100000 + qosData[i].priority * 10000); // Sleep for longer if higher priority
    }

    // Print QoS data received
    printf("\nQoS data received:\n");
    for (int i = 0; i < 10; i++) {
        printf("QoS ID %d, priority %d, size %d bytes, data:\n", qosData[i].id, qosData[i].priority, qosData[i].data.size);
        for (int j = 0; j < qosData[i].data.size; j++) {
            printf("%02X ", qosData[i].data.data[j]);
        }
        printf("\n");
    }

    return 0;
}