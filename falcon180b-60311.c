//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<limits.h>
#include<stdbool.h>

#define MAX 100
#define V 9

int graph[MAX][MAX];
int n;
int color[MAX];

void createGraph();
void displayGraph();
void colorGraph(int vertex);

int main()
{
    createGraph();
    displayGraph();
    colorGraph(0);

    return 0;
}

void createGraph()
{
    int i, j, count = 0;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(i!= j)
            {
                graph[i][j] = count++;
            }
            else
            {
                graph[i][j] = 0;
            }
        }
    }
}

void displayGraph()
{
    int i, j;

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(graph[i][j]!= 0)
            {
                printf("%d ", graph[i][j]);
            }
            else
            {
                printf("0 ");
            }
        }
        printf("\n");
    }
}

void colorGraph(int vertex)
{
    int i, j, count = 0;

    for(i = 0; i < n; i++)
    {
        if(graph[vertex][i]!= 0)
        {
            color[i] = count++;
        }
    }

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
        {
            if(graph[i][j]!= 0 && color[i]!= color[j])
            {
                colorGraph(j);
            }
        }
    }
}