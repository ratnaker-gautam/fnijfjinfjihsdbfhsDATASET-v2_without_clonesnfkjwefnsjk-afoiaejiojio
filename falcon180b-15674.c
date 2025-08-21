//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_COLORS 100

typedef struct {
    int id;
    int color;
} Node;

int colorList[MAX_COLORS];
int numColors = 0;

void initializeColorList() {
    for (int i = 0; i < MAX_COLORS; i++) {
        colorList[i] = -1;
    }
    numColors = 0;
}

int getNextColor() {
    int color = 0;
    while (color < MAX_COLORS && colorList[color]!= -1) {
        color++;
    }
    if (color == MAX_COLORS) {
        printf("Error: No more colors available\n");
        exit(1);
    }
    colorList[color] = numColors;
    numColors++;
    return color;
}

void printColorList() {
    printf("Color List:\n");
    for (int i = 0; i < numColors; i++) {
        printf("%d ", colorList[i]);
    }
    printf("\n");
}

int isValidColor(int nodeId, int color) {
    for (int i = 0; i < numColors; i++) {
        if (colorList[i] == nodeId) {
            if (i == color) {
                return 0;
            }
        }
    }
    return 1;
}

void colorGraph(Node nodes[], int numNodes) {
    initializeColorList();
    int startNode = rand() % numNodes;
    nodes[startNode].color = getNextColor();
    for (int i = 1; i < numNodes; i++) {
        int nodeId = (startNode + i) % numNodes;
        while (!isValidColor(nodeId, nodes[nodeId].color = getNextColor())) {
            ;
        }
    }
}

void printGraph(Node nodes[], int numNodes) {
    for (int i = 0; i < numNodes; i++) {
        printf("%d (%d)\n", nodes[i].id, nodes[i].color);
    }
}

int main() {
    srand(time(NULL));
    int numNodes = rand() % MAX_NODES + 1;
    Node nodes[numNodes];
    for (int i = 0; i < numNodes; i++) {
        nodes[i].id = i;
    }
    colorGraph(nodes, numNodes);
    printGraph(nodes, numNodes);
    return 0;
}