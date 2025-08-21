//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: real-life
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#define V 9
#define INF INT_MAX

int graph[V][V];
int dist[V];
int parent[V];
int visited[V];
int color[V];

void dijkstra(int start)
{
    int i,j,k,u,v;
    for(i=0;i<V;i++)
    {
        dist[i]=INF;
        color[i]=0;
        visited[i]=0;
    }
    dist[start]=0;
    color[start]=1;
    for(k=0;k<V-1;k++)
    {
        for(i=0;i<V;i++)
        {
            for(j=0;j<V;j++)
            {
                if(graph[i][j]!=INF&&dist[i]!=INF&&dist[i]+graph[i][j]<dist[j])
                {
                    dist[j]=dist[i]+graph[i][j];
                    parent[j]=i;
                }
            }
        }
    }
    for(i=0;i<V;i++)
    {
        if(visited[i]==0)
        {
            k=i;
            while(k!=-1)
            {
                v=parent[k];
                color[v]=(color[v]+1)%6;
                k=parent[v];
            }
        }
    }
}

int main()
{
    int i,j,start;
    for(i=0;i<V;i++)
    {
        for(j=0;j<V;j++)
        {
            graph[i][j]=rand()%100;
        }
    }
    start=rand()%V;
    dijkstra(start);
    printf("\nVertex\t Distance\t Color\n");
    for(i=0;i<V;i++)
    {
        printf("%d\t\t%d\t\t%d\n",i,dist[i],color[i]);
    }
    return 0;
}