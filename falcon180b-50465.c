//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: configurable
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
#include<limits.h>

#define MAX_NODES 10
#define MAX_COLORS 4

//graph representation as an adjacency list
int graph[MAX_NODES][MAX_NODES] = {{0, 1, 0, 0}, {0, 0, 1, 0}, {0, 1, 0, 1}, {0, 0, 1, 1}};

//function to check if a color can be assigned to a node
bool isColorSafe(int node, int color, int colors[MAX_NODES]) {
    for(int i=0; i<node; i++) {
        if(colors[i] == color) {
            return false;
        }
    }
    return true;
}

//function to backtrack and try a different color
void backtrack(int node, int colors[MAX_NODES], int currentColor) {
    for(int i=currentColor+1; i<MAX_COLORS; i++) {
        if(isColorSafe(node, i, colors)) {
            colors[node] = i;
            if(node == MAX_NODES-1) {
                for(int j=0; j<MAX_NODES; j++) {
                    printf("%d ", colors[j]);
                }
                printf("\n");
            } else {
                color(node+1, colors);
            }
            return;
        }
    }
}

//recursive function to color the graph
void color(int node, int colors[MAX_NODES]) {
    if(node == MAX_NODES) {
        for(int i=0; i<MAX_NODES; i++) {
            printf("%d ", colors[i]);
        }
        printf("\n");
        return;
    }
    for(int i=1; i<=MAX_COLORS; i++) {
        colors[node] = i;
        if(isColorSafe(node, i, colors)) {
            color(node+1, colors);
        } else {
            backtrack(node, colors, i);
        }
    }
}

//main function to run the program
int main() {
    int colors[MAX_NODES];
    color(0, colors);
    return 0;
}