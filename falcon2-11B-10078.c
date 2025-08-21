//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int i, j;
    int n;
    int graph[100][100];

    // Initialize the graph with all zeroes
    for(i = 0; i < 100; i++) {
        for(j = 0; j < 100; j++) {
            graph[i][j] = 0;
        }
    }

    // Add edges to the graph
    graph[0][1] = 1;
    graph[1][2] = 1;
    graph[2][0] = 1;
    graph[2][3] = 1;
    graph[3][4] = 1;
    graph[4][5] = 1;
    graph[5][6] = 1;
    graph[6][7] = 1;
    graph[7][8] = 1;
    graph[8][9] = 1;
    graph[9][0] = 1;
    graph[0][9] = 1;
    graph[9][1] = 1;
    graph[1][0] = 1;
    graph[1][2] = 1;
    graph[2][3] = 1;
    graph[3][4] = 1;
    graph[4][5] = 1;
    graph[5][6] = 1;
    graph[6][7] = 1;
    graph[7][8] = 1;
    graph[8][9] = 1;

    // Print the graph
    printf("Adjacency Matrix of Graph:\n");
    for(i = 0; i < 100; i++) {
        for(j = 0; j < 100; j++) {
            if(graph[i][j] == 1) {
                printf(" 1");
            } else {
                printf(" 0");
            }
        }
        printf("\n");
    }

    return 0;
}