//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_NODES 10
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int latency; // in milliseconds
    int packetLoss; // in percentage
} Node;

void displayQoS(Node nodes[], int count) {
    printf("\nThe QoS of our beloved network:\n");
    printf("---------------------------------------------------------\n");
    printf("| Node        | Latency (ms) | Packet Loss (%)         |\n");
    printf("---------------------------------------------------------\n");
    for(int i = 0; i < count; i++) {
        printf("| %-10s | %-12d | %-22d |\n", nodes[i].name, nodes[i].latency, nodes[i].packetLoss);
    }
    printf("---------------------------------------------------------\n\n");
}

void loveInTheNetwork(Node nodes[], int count) {
    for (int i = 0; i < count; i++) {
        if (nodes[i].packetLoss > 10) {
            printf("Oh, lamentable fate! The packet loss for %s is too high, let us weep!\n", nodes[i].name);
        } else {
            printf("Sweet joy! The network within %s breathes with life and love!\n", nodes[i].name);
        }
    }
}

int main() {
    Node nodes[MAX_NODES];
    int count = 0;

    strcpy(nodes[count].name, "Verona");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    strcpy(nodes[count].name, "Mantua");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    strcpy(nodes[count].name, "Capulet");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    strcpy(nodes[count].name, "Montague");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    strcpy(nodes[count].name, "Rooftop");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    strcpy(nodes[count].name, "Ball");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    strcpy(nodes[count].name, "Tybalt");
    nodes[count].latency = rand() % 100 + 1;
    nodes[count].packetLoss = rand() % 20;
    count++;

    // Display QoS
    displayQoS(nodes, count);
    
    // Monitor the QoS lovingly
    loveInTheNetwork(nodes, count);

    // Sleep and repeat (for activity simulation)
    for (int i = 0; i < 5; i++) { // Runs monitoring 5 times
        printf("A moment of silence, as we wait...\n");
        sleep(3); // Wait for 3 seconds

        for (int j = 0; j < count; j++) {
            nodes[j].latency = rand() % 100 + 1;
            nodes[j].packetLoss = rand() % 20;
        }

        // Display updated QoS
        displayQoS(nodes, count);
        loveInTheNetwork(nodes, count);
    }

    printf("But what cruel hand may sever our connection? Farewell, dear nodes!\n");
    return 0;
}