//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 50
#define MAX_CONNECTIONS 10

typedef struct Node {
    char name[20];
    int connections[MAX_CONNECTIONS];
    int connectionCount;
} Node;

typedef struct Network {
    Node nodes[MAX_NODES];
    int nodeCount;
} Network;

void initializeNetwork(Network *network) {
    network->nodeCount = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        network->nodes[i].connectionCount = 0;
    }
    printf("🚀 Network initialized! Ready to map your topology! 🌐\n");
}

void addNode(Network *network, const char *nodeName) {
    if (network->nodeCount < MAX_NODES) {
        strcpy(network->nodes[network->nodeCount].name, nodeName);
        network->nodes[network->nodeCount].connectionCount = 0;
        network->nodeCount++;
        printf("🎉 Node '%s' added to the network! 🎊\n", nodeName);
    } else {
        printf("⚠️ Maximum nodes limit reached! Can't add more nodes! 🚫\n");
    }
}

void addConnection(Network *network, const char *nodeFrom, const char *nodeTo) {
    int fromIndex = -1, toIndex = -1;
    
    for (int i = 0; i < network->nodeCount; i++) {
        if (strcmp(network->nodes[i].name, nodeFrom) == 0) {
            fromIndex = i;
        }
        if (strcmp(network->nodes[i].name, nodeTo) == 0) {
            toIndex = i;
        }
    }

    if (fromIndex < 0 || toIndex < 0) {
        printf("⚠️ One or both nodes not found! Check your names! 🧐\n");
        return;
    }

    if (network->nodes[fromIndex].connectionCount < MAX_CONNECTIONS) {
        network->nodes[fromIndex].connections[network->nodes[fromIndex].connectionCount++] = toIndex;
        printf("🔗 Connection established between '%s' and '%s'! ✨\n", nodeFrom, nodeTo);
    } else {
        printf("⚠️ No more connections can be made from node '%s'! 🚫\n", nodeFrom);
    }
}

void displayNetwork(Network *network) {
    printf("\n🌍 Network Topology:\n");
    for (int i = 0; i < network->nodeCount; i++) {
        printf("📡 Node: %s -> Connected to: ", network->nodes[i].name);
        for (int j = 0; j < network->nodes[i].connectionCount; j++) {
            printf("%s ", network->nodes[network->nodes[i].connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    Network myNetwork;
    initializeNetwork(&myNetwork);
    
    printf("🛠️ Let's create our network! Type 'add node <name>' to add nodes. Type 'connect <from> <to>' to connect them!\n");
    
    char command[100];
    
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline

        if (strncmp(command, "add node ", 9) == 0) {
            addNode(&myNetwork, command + 9);
        } else if (strncmp(command, "connect ", 8) == 0) {
            char *from = strtok(command + 8, " ");
            char *to = strtok(NULL, " ");
            if (from && to) {
                addConnection(&myNetwork, from, to);
            } else {
                printf("⚠️ Please specify both nodes for connection! 🤔\n");
            }
        } else if (strcmp(command, "display") == 0) {
            displayNetwork(&myNetwork);
        } else if (strcmp(command, "exit") == 0) {
            printf("🔚 Exiting the network mapper. See you next time! 👋\n");
            break;
        } else {
            printf("⚠️ Unknown command: '%s'! Try 'add node', 'connect', or 'display'.\n", command);
        }
    }
    
    return 0;
}