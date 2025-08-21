//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: puzzling
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define MAX_NODES 100
#define MAX_EDGES 500
#define MAX_DISTANCE 1000

typedef struct{
    int node;
    int weight;
}Edge;

typedef struct{
    int visited[MAX_NODES];
    int distance[MAX_NODES];
    int previous[MAX_NODES];
}Graph;

void initGraph(Graph* graph){
    for(int i=0;i<MAX_NODES;i++){
        graph->visited[i]=0;
        graph->distance[i]=MAX_DISTANCE;
        graph->previous[i]=-1;
    }
}

void addEdge(Graph* graph,int u,int v,int weight){
    Edge edge1,edge2;
    edge1.node=u;
    edge1.weight=weight;
    edge2.node=v;
    edge2.weight=weight;
    graph->distance[u]=0;
    graph->distance[v]=0;
    graph->previous[u]=-2;
    graph->previous[v]=-2;
    int i=0;
    while(i<graph->distance[u] && i<graph->distance[v]){
        int minDistance=graph->distance[u];
        if(graph->distance[v]<minDistance){
            minDistance=graph->distance[v];
        }
        i++;
        for(int j=0;j<MAX_NODES;j++){
            if(!graph->visited[j] && graph->distance[j]>minDistance){
                graph->distance[j]=minDistance+1;
                graph->previous[j]=i;
            }
        }
    }
    printf("Shortest path from %d to %d is %d\n",u,v,graph->distance[v]);
}

void main(){
    Graph graph;
    initGraph(&graph);
    addEdge(&graph,0,1,3);
    addEdge(&graph,0,4,5);
    addEdge(&graph,1,2,2);
    addEdge(&graph,1,4,2);
    addEdge(&graph,2,3,1);
    addEdge(&graph,3,4,4);
    int source,destination;
    printf("Enter source node: ");
    scanf("%d",&source);
    printf("Enter destination node: ");
    scanf("%d",&destination);
    addEdge(&graph,source,destination,0);
    int i=0;
    while(i<MAX_NODES){
        if(graph.distance[i]==MAX_DISTANCE){
            printf("%d is not reachable from node %d\n",i,source);
        }
        i++;
    }
}