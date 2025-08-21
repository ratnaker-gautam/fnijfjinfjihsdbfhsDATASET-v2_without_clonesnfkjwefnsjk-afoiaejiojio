//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define V 9
#define NIL -1

int adj[V][V];
int color[V];

void initialize() {
    int i,j;
    for(i=0;i<V;i++) {
        for(j=0;j<V;j++) {
            adj[i][j] = NIL;
        }
    }
}

void addEdge(int v, int w) {
    adj[v][w] = 1;
    adj[w][v] = 1;
}

void printSolution(int v) {
    int i;
    for(i=0;i<v;i++) {
        printf("%d ", color[i]);
    }
    printf("\n");
}

int isSafe(int v, int c, int i) {
    int j;
    for(j=0;j<v;j++) {
        if(adj[i][j] == 1 && color[j] == c) {
            return 0;
        }
    }
    return 1;
}

void backtrack(int v, int i) {
    color[i] = 0;
    for(int c=1;c<=v;c++) {
        if(isSafe(v,c,i)) {
            color[i] = c;
            if(i == v-1) {
                printSolution(v);
            } else {
                backtrack(v,i+1);
            }
        }
    }
}

void colorGraph(int v) {
    int i;
    for(i=0;i<v;i++) {
        color[i] = 0;
    }
    backtrack(v,0);
}

int main() {
    int i,j;
    srand(time(0));
    initialize();
    addEdge(0,1);
    addEdge(0,2);
    addEdge(0,3);
    addEdge(0,4);
    addEdge(1,5);
    addEdge(1,6);
    addEdge(2,7);
    addEdge(3,8);
    colorGraph(V);
    return 0;
}