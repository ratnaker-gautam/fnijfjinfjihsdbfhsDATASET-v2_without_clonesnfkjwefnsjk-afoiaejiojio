//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: rigorous
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define MAX 100

int graph[MAX][MAX];
int n;
int color[MAX];
int count[MAX];
int flag=0;

void initialize()
{
    int i,j;
    for(i=0;i<MAX;i++)
    {
        for(j=0;j<MAX;j++)
        {
            graph[i][j]=0;
        }
    }
    printf("\nEnter the number of vertices: ");
    scanf("%d",&n);
    srand(time(NULL));
    for(i=0;i<n;i++)
    {
        color[i]=rand()%MAX;
        count[color[i]]++;
    }
}

void print_graph()
{
    int i,j;
    for(i=0;i<MAX;i++)
    {
        for(j=0;j<MAX;j++)
        {
            printf("%d ",graph[i][j]);
        }
        printf("\n");
    }
}

int check_graph()
{
    int i,j;
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            if(graph[i][j]==1 && color[i]==color[j])
            {
                flag=1;
                break;
            }
        }
        if(flag==1)
        {
            break;
        }
    }
    return flag;
}

void color_graph()
{
    int i,j;
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            if(graph[i][j]==1)
            {
                graph[i][j]=color[i];
            }
        }
    }
}

int main()
{
    int i,j;
    initialize();
    printf("\nThe initial graph is:\n");
    print_graph();
    while(flag==0)
    {
        printf("\nThe colored graph is:\n");
        color_graph();
        print_graph();
        flag=check_graph();
    }
    printf("\nThe final colored graph is:\n");
    print_graph();
    return 0;
}