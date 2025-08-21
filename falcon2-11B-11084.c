//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NODES 100

typedef struct {
    char name[20];
    int port;
} Node;

int main() {
    // Generate random network topology
    Node nodes[MAX_NODES];
    srand(time(NULL));
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].port = rand() % 65535;
        strcpy(nodes[i].name, "Node");
        sprintf(nodes[i].name + strlen(nodes[i].name), "%d", i);
    }

    // Print network topology
    printf("Network Topology:\n");
    for (int i = 0; i < MAX_NODES; i++) {
        printf("%s (Port: %d)\n", nodes[i].name, nodes[i].port);
    }

    // Calculate network distance
    int distance[MAX_NODES][MAX_NODES];
    for (int i = 0; i < MAX_NODES; i++) {
        distance[i][i] = 0;
    }
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = i + 1; j < MAX_NODES; j++) {
            distance[i][j] = distance[j][i] = abs(nodes[i].port - nodes[j].port);
        }
    }

    // Print network distance
    printf("Network Distance:\n");
    for (int i = 0; i < MAX_NODES; i++) {
        for (int j = 0; j < MAX_NODES; j++) {
            printf("%d ", distance[i][j]);
        }
        printf("\n");
    }

    return 0;
}