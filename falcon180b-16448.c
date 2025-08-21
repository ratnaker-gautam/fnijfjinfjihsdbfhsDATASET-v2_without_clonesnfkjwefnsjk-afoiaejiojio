//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

int graph[MAX][MAX];
int visited[MAX][MAX] = {0};
int path[MAX][MAX] = {0};

void create_graph(int graph[MAX][MAX]) {
    int i, j;
    for(i=0; i<MAX; i++) {
        for(j=0; j<MAX; j++) {
            graph[i][j] = rand()%2;
        }
    }
}

void print_graph(int graph[MAX][MAX]) {
    int i, j;
    for(i=0; i<MAX; i++) {
        for(j=0; j<MAX; j++) {
            if(graph[i][j] == 0)
                printf("  ");
            else
                printf("* ");
        }
        printf("\n");
    }
}

void dfs(int graph[MAX][MAX], int x, int y, int path[MAX][MAX]) {
    path[x][y] = 1;
    visited[x][y] = 1;
    int i, j;
    if(x>0 && graph[x-1][y] == 1 && visited[x-1][y] == 0)
        dfs(graph, x-1, y, path);
    if(x<MAX-1 && graph[x+1][y] == 1 && visited[x+1][y] == 0)
        dfs(graph, x+1, y, path);
    if(y>0 && graph[x][y-1] == 1 && visited[x][y-1] == 0)
        dfs(graph, x, y-1, path);
    if(y<MAX-1 && graph[x][y+1] == 1 && visited[x][y+1] == 0)
        dfs(graph, x, y+1, path);
}

int main() {
    srand(time(NULL));
    int graph[MAX][MAX];
    create_graph(graph);
    print_graph(graph);
    int startx, starty, endx, endy;
    printf("Enter starting point: ");
    scanf("%d %d", &startx, &starty);
    printf("Enter ending point: ");
    scanf("%d %d", &endx, &endy);
    dfs(graph, startx, starty, path);
    printf("\n");
    print_graph(path);
    printf("\n");
    if(path[endx][endy] == 1)
        printf("Path found!\n");
    else
        printf("Path not found!\n");
    return 0;
}