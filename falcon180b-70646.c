//Falcon-180B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: calm
#include<stdio.h>
#include<limits.h>
#include<stdlib.h>

#define V 9

int dist[V][V];
int parent[V][V];
int visited[V];

struct edge{
    int u,v,w;
};

void dijkstra(int src,int dest)
{
    int u,v,min,i,j;

    for(i=0;i<V;i++)
    {
        dist[src][i]=INT_MAX;
        parent[src][i]=-1;
    }

    dist[src][src]=0;

    for(i=1;i<V;i++)
    {
        min=INT_MAX;
        u=0;
        for(j=0;j<V;j++)
        {
            if(dist[src][j]!=INT_MAX && dist[src][j]+dist[j][dest]<min)
            {
                min=dist[src][j]+dist[j][dest];
                u=j;
            }
        }

        for(v=0;v<V;v++)
        {
            if(dist[src][v]>dist[src][u]+dist[u][v])
            {
                dist[src][v]=dist[src][u]+dist[u][v];
                parent[src][v]=u;
            }
        }
    }

    printf("\nVertex\t Distance from Source\n");
    for(i=0;i<V;i++)
    {
        printf("%d \t %d\n",i,dist[src][i]);
    }
}

int main()
{
    int i,j,u,v,w;

    int graph[V][V]={{0,4,0},{4,0,8},{0,8,2},{6,8,0},{6,4,8},{8,6,0},{2,6,0},{8,2,2},{4,6,4}};

    for(i=0;i<V;i++)
    {
        for(j=0;j<V;j++)
        {
            if(graph[i][j]!=0)
            {
                struct edge e;
                e.u=i;
                e.v=j;
                e.w=graph[i][j];
                printf("\nEdge %d - (%d,%d) - Weight %d\n",e.u,e.v,e.w);
            }
        }
    }

    int src=0,dest=8;

    dijkstra(src,dest);

    return 0;
}