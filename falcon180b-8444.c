//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<time.h>
#include<stdbool.h>
#define V 9
#define inf INT_MAX

int adj[V][V];
int dist[V];
int parent[V];
int n;

void init(int graph[V][V])
{
    int i,j,k;
    for(i=0;i<V;i++)
    {
        for(j=0;j<V;j++)
        {
            graph[i][j]=0;
        }
    }
}

void prim(int graph[V][V])
{
    int u,v,w,min,i,j,k;
    for(i=0;i<V;i++)
    {
        parent[i]=-1;
        dist[i]=inf;
    }
    dist[0]=0;
    for(i=0;i<V-1;i++)
    {
        u=rand()%V;
        for(j=0;j<V;j++)
        {
            if(graph[u][j]!=0&&dist[u]!=inf)
            {
                if(dist[j]>dist[u]+graph[u][j])
                {
                    dist[j]=dist[u]+graph[u][j];
                    parent[j]=u;
                }
            }
        }
    }
    printf("\nVertex\t Distance\tPath");
    for(i=0;i<V;i++)
    {
        printf("\n%d \t\t %d \t\t",i,dist[i]);
        if(parent[i]!=-1)
        {
            k=i;
            while(k!=-1)
            {
                printf("%d ",k);
                k=parent[k];
            }
        }
    }
}

int main()
{
    int graph[V][V];
    int i,j,k,l;
    init(graph);
    printf("\nEnter the number of edges:");
    scanf("%d",&n);
    printf("\nEnter the edges with their respective weights:\n");
    for(i=0;i<n;i++)
    {
        scanf("%d %d %d",&i,&j,&k);
        graph[i][j]=k;
        graph[j][i]=k;
    }
    printf("\nThe minimum spanning tree is:");
    prim(graph);
    return 0;
}