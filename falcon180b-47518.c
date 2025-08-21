//Falcon-180B DATASET v1.0 Category: Pathfinding algorithms ; Style: configurable
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<stdbool.h>

#define V 9

int dist[V][V];
int parent[V][V];

void dijkstra(int graph[V][V],int src)
{
    int u,v,i,min,k;
    bool visited[V];

    for(i=0;i<V;i++)
        dist[src][i]=INT_MAX,parent[src][i]=-1;

    dist[src][src]=0;

    for(k=0;k<V-1;k++)
    {
        min=INT_MAX;
        for(i=0;i<V;i++)
        {
            if(dist[src][i]!=INT_MAX && visited[i]==false)
            {
                for(v=0;v<V;v++)
                {
                    if((dist[src][i]+graph[i][v])<dist[src][v])
                    {
                        dist[src][v]=dist[src][i]+graph[i][v];
                        parent[src][v]=i;
                    }
                }
            }
        }
    }
}

void printSolution(int parent[],int n)
{
    int i;
    printf("\nVertex\tPath");
    for(i=0;i<n;i++)
        printf("\n%d\t",i);
    printf("\n");

    for(i=0;i<n;i++)
    {
        if(parent[i]!=-1)
            printf("%d\t",parent[i]);
        else
            printf("\t");
    }
}

int main()
{
    int graph[V][V]={{0,4,0},{4,0,8},{0,8,0},{6,8,0},{8,6,0},{8,0,2},{2,0,2},{6,2,4},{4,6,8}};
    int src=0;

    dijkstra(graph,src);

    printSolution(parent,V);

    return 0;
}