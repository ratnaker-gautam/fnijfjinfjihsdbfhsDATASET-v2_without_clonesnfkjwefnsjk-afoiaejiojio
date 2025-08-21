//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define V 9

int graph[V][V];
int visited[V];
int parent[V];

void addedge(int u,int v)
{
    graph[u][v]=1;
    graph[v][u]=1;
}

void dfs(int v)
{
    visited[v]=1;
    printf("%d ",v);
    int i;
    for(i=0;i<V;i++)
    {
        if(graph[v][i]==1 && visited[i]==0)
        {
            parent[i]=v;
            dfs(i);
        }
    }
}

int main()
{
    int i,j;
    for(i=0;i<V;i++)
    {
        for(j=0;j<V;j++)
        {
            graph[i][j]=0;
        }
    }
    addedge(0,1);
    addedge(0,7);
    addedge(1,2);
    addedge(1,7);
    addedge(2,3);
    addedge(2,5);
    addedge(2,8);
    addedge(3,4);
    addedge(3,5);
    addedge(4,5);
    addedge(5,6);
    addedge(6,7);
    addedge(7,8);
    printf("Enter the starting vertex: ");
    scanf("%d",&i);
    dfs(i);
    return 0;
}