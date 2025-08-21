//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: funny
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<limits.h>

#define V 9
#define INF INT_MAX

int dist[V][V];
int parent[V][V];
int graph[V][V];

void init()
{
    int i,j,k;
    for(i=0;i<V;i++)
    {
        for(j=0;j<V;j++)
        {
            graph[i][j] = rand() % 3;
            dist[i][j] = INF;
            parent[i][j] = -1;
        }
    }
    dist[0][1] = 0;
}

void dijkstra(int spt, int ev)
{
    int u,v,w;
    int i,j,k;
    int min_dist = INF, min_node;
    for(k=0;k<V;k++)
    {
        for(i=0;i<V;i++)
        {
            for(j=0;j<V;j++)
            {
                if(graph[i][j] && dist[i][k]!= INF && dist[k][j] > dist[i][j] + graph[i][k])
                {
                    dist[k][j] = dist[i][j] + graph[i][k];
                    parent[k][j] = i;
                }
            }
        }
    }
    for(i=0;i<V;i++)
    {
        if(dist[spt][i] <= dist[spt][ev])
        {
            for(j=0;j<V;j++)
            {
                if(dist[i][j]!= INF && dist[i][j] + dist[spt][ev] == dist[spt][i])
                {
                    printf("%d - %d : %d\n",i,j,dist[spt][ev]);
                }
            }
        }
    }
}

void main()
{
    int i,j,k;
    int spt,ev;
    srand(time(NULL));
    init();
    printf("Enter the source and destination nodes : ");
    scanf("%d %d",&spt,&ev);
    dijkstra(spt,ev);
}