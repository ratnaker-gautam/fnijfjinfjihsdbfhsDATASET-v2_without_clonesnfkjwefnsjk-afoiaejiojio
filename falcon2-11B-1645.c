//Falcon2-11B DATASET v1.0 Category: Graph Coloring Problem ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>

int isSafe(int **graph, int node, int color){
    for (int i=0; i<node; i++) {
        if (graph[i][node] == 1 && color == graph[i][node]) {
            return 0;
        }
    }
    return 1;
}

void graph_coloring(int **graph, int node, int color){
    int i,j;
    for (i=0; i<node; i++) {
        for (j=0; j<node; j++) {
            graph[i][j] = 0;
        }
    }

    for (i=0; i<node; i++) {
        for (j=0; j<node; j++){
            if (isSafe(graph, node, i)){
                graph[i][j] = 1;
                color++;
                graph_coloring(graph, node, color);
                graph[i][j] = 0;
                color--;
            }
        }
    }
}

int main(){
    int i,j;
    int node = 5;
    int graph[node][node];
    int color = 1;

    // Graph construction
    for(i=0; i<node; i++){
        for(j=0; j<node; j++){
            if (i==j){
                graph[i][j] = 1;
            }
            else {
                graph[i][j] = 0;
            }
        }
    }

    graph_coloring(graph, node, color);

    // Printing the colored graph
    for(i=0; i<node; i++){
        for(j=0; j<node; j++){
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    return 0;
}