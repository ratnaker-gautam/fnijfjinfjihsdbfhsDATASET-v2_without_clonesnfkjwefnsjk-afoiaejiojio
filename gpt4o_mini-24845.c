//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int id;
} Device;

typedef struct {
    int adjMatrix[MAX_DEVICES][MAX_DEVICES];
    int numDevices;
    Device devices[MAX_DEVICES];
} Topology;

void initTopology(Topology *topo) {
    topo->numDevices = 0;
    for (int i = 0; i < MAX_DEVICES; i++) {
        for (int j = 0; j < MAX_DEVICES; j++) {
            topo->adjMatrix[i][j] = 0; // Initialize adjacency matrix to 0
        }
    }
}

int addDevice(Topology *topo, const char *name) {
    if (topo->numDevices >= MAX_DEVICES) {
        printf("Max devices limit reached!\n");
        return -1;
    }
    strcpy(topo->devices[topo->numDevices].name, name);
    topo->devices[topo->numDevices].id = topo->numDevices;
    topo->numDevices++;
    return topo->numDevices - 1; // Return the ID of the new device
}

void connectDevices(Topology *topo, int id1, int id2) {
    if (id1 >= 0 && id1 < topo->numDevices && id2 >= 0 && id2 < topo->numDevices) {
        topo->adjMatrix[id1][id2] = 1;
        topo->adjMatrix[id2][id1] = 1; // Undirected connection
    } else {
        printf("Invalid device IDs!\n");
    }
}

void displayTopology(const Topology *topo) {
    printf("Network Topology:\n");
    for (int i = 0; i < topo->numDevices; i++) {
        printf("%s (ID: %d)\n", topo->devices[i].name, topo->devices[i].id);
    }
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < topo->numDevices; i++) {
        for (int j = 0; j < topo->numDevices; j++) {
            printf("%d ", topo->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void freeTopology(Topology *topo) {
    // In this case, there's nothing to free as everything is statically allocated
    memset(topo, 0, sizeof(Topology)); // Clear the topology structure
}

int main() {
    Topology myTopology;
    initTopology(&myTopology);

    int id1 = addDevice(&myTopology, "Router");
    int id2 = addDevice(&myTopology, "Switch");
    int id3 = addDevice(&myTopology, "Server");
    int id4 = addDevice(&myTopology, "PC_Workstation");

    connectDevices(&myTopology, id1, id2);
    connectDevices(&myTopology, id2, id3);
    connectDevices(&myTopology, id2, id4);

    displayTopology(&myTopology);
    
    freeTopology(&myTopology); // Cleaning up the topology
    return 0;
}