//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: thoughtful
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<math.h>
#include<time.h>
#include<string.h>
#include<ctype.h>
#define MAX 10000

typedef struct
{
    int v;
    int color;
    int w;
}edge;

int V,E;
int **graph;

int color[MAX];

void init()
{
    int i,j;
    for(i=0;i<MAX;i++)
    {
        color[i]=-1;
    }
}

void create_graph()
{
    int i,j,k;
    printf("Enter the number of vertices and edges\n");
    scanf("%d%d",&V,&E);

    graph=(int **)malloc(V*sizeof(int *));
    for(i=0;i<V;i++)
    {
        graph[i]=(int *)malloc(V*sizeof(int));
        for(j=0;j<V;j++)
        {
            graph[i][j]=0;
        }
    }

    printf("Enter the edges\n");
    for(i=0;i<E;i++)
    {
        printf("Enter the vertices of edge %d\n",i+1);
        scanf("%d%d",&j,&k);
        graph[j][k]=graph[k][j]=1;
    }
}

int is_safe(int v,int c,int k)
{
    int i;
    for(i=0;i<V;i++)
    {
        if(graph[v][i]==1 && color[i]==c)
        {
            return 0;
        }
    }
    for(i=0;i<V;i++)
    {
        if(graph[k][i]==1 && color[i]==c)
        {
            return 0;
        }
    }
    return 1;
}

void color_graph(int v,int c)
{
    int i;
    color[v]=c;
    for(i=0;i<V;i++)
    {
        if(graph[v][i]==1 && color[i]==-1)
        {
            color_graph(i,c);
        }
    }
}

void backtrack(int v,int c)
{
    int i;
    for(i=0;i<V;i++)
    {
        if(graph[v][i]==1 && color[i]==-1)
        {
            color[i]=c;
            backtrack(i,c);
        }
    }
}

int main()
{
    int i,j,k;
    init();
    create_graph();

    int max_color=1;
    int **result=NULL;
    for(i=0;i<V;i++)
    {
        if(color[i]==-1)
        {
            color[i]=max_color++;
            result=(int **)realloc(result,max_color*sizeof(int *));
            result[max_color-1]=(int *)malloc(V*sizeof(int));
            color_graph(i,max_color-1);
        }
    }

    for(i=0;i<V;i++)
    {
        for(j=0;j<V;j++)
        {
            if(graph[i][j]==1)
            {
                printf("Edge (%d,%d) has color %d\n",i,j,result[color[i]][j]);
            }
        }
    }

    return 0;
}