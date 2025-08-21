//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKETS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int priority;
} DataPacket;

void printPackets(DataPacket packets[], int count) {
    for (int i = 0; i < count; i++) {
        printf("Packet Name: %s, Priority: %d\n", packets[i].name, packets[i].priority);
    }
}

// Function to compare packets by priority for sorting
int compare(const void *a, const void *b) {
    DataPacket *packetA = (DataPacket *)a;
    DataPacket *packetB = (DataPacket *)b;
    return packetB->priority - packetA->priority; // Descending order
}

int main() {
    DataPacket packets[MAX_PACKETS];
    int packetCount = 0;

    printf("=== Cyberpunk Data Packet Sorter ===\n");

    // Input packet data
    while (packetCount < MAX_PACKETS) {
        char input[MAX_NAME_LEN + 10]; // +10 for priority input
        printf("Enter packet name (or type 'exit' to finish): ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Removing trailing newline

        if (strcmp(input, "exit") == 0) {
            break;
        }

        strncpy(packets[packetCount].name, input, MAX_NAME_LEN);

        printf("Enter priority (integer value) for packet '%s': ", packets[packetCount].name);
        scanf("%d", &packets[packetCount].priority);
        getchar(); // Clear the newline character from input buffer

        packetCount++;
    }

    printf("\n--- Unsorted Packets ---\n");
    printPackets(packets, packetCount);

    // Sorting packets based on priority
    qsort(packets, packetCount, sizeof(DataPacket), compare);

    printf("\n--- Sorted Packets By Priority ---\n");
    printPackets(packets, packetCount);

    printf("\n=== End of Data Packet Sorter ===\n");

    return 0;
}