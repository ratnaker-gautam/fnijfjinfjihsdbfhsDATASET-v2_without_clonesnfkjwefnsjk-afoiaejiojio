//Falcon-180B DATASET v1.0 Category: Drone Remote Control ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define TRUE 1
#define FALSE 0
#define OK 0
#define ERROR -1
#define INFEASIBLE -2

#define V 4
#define E 6

typedef struct{
    int adjvex[V];
    int adjvexnum;
}Adjvex;

typedef struct{
    int vex[V];
    int vexnum;
    Adjvex adjvex[V];
}Graph;

void add_edge(Graph* graph, int u, int v){
    Adjvex* adjvex = &graph->adjvex[u];
    int i;
    for(i=0; i<adjvex->adjvexnum; i++){
        if(adjvex->adjvex[i] == v)
            return;
    }
    adjvex->adjvex[adjvex->adjvexnum++] = v;
    adjvex = &graph->adjvex[v];
    adjvex->adjvex[adjvex->adjvexnum++] = u;
}

int dfs(Graph* graph, int s, int* visited){
    int i;
    visited[s] = TRUE;
    for(i=0; i<graph->adjvex[s].adjvexnum; i++){
        int v = graph->adjvex[s].adjvex[i];
        if(!visited[v] && dfs(graph, v, visited) == FALSE)
            return FALSE;
    }
    return TRUE;
}

int check_graph(Graph* graph){
    int i;
    int* visited = (int*)malloc(sizeof(int)*graph->vexnum);
    for(i=0; i<graph->vexnum; i++){
        if(dfs(graph, i, visited) == FALSE)
            return FALSE;
    }
    return TRUE;
}

int main(){
    Graph graph;
    int i;
    for(i=0; i<V; i++){
        graph.vex[i] = i;
        graph.adjvex[i].adjvexnum = 0;
    }
    add_edge(&graph, 0, 1);
    add_edge(&graph, 0, 2);
    add_edge(&graph, 1, 2);
    add_edge(&graph, 2, 0);
    add_edge(&graph, 2, 3);
    add_edge(&graph, 3, 3);

    if(check_graph(&graph) == FALSE)
        printf("This graph contains a cycle!\n");
    else
        printf("This graph does not contain a cycle.\n");

    return 0;
}