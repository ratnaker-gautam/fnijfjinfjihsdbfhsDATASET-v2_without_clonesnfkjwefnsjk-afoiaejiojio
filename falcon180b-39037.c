//Falcon-180B DATASET v1.0 Category: Graph Coloring Problem ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_VERTEX 100
#define MAX_THREAD 4

int graph[MAX_VERTEX][MAX_VERTEX];
int visited[MAX_VERTEX];
int color[MAX_VERTEX];
int result[MAX_VERTEX];

void init_graph() {
    for (int i = 0; i < MAX_VERTEX; i++) {
        for (int j = 0; j < MAX_VERTEX; j++) {
            graph[i][j] = 0;
        }
    }
}

void read_graph() {
    FILE *fp;
    fp = fopen("graph.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    int u, v;
    while (fscanf(fp, "%d %d", &u, &v)!= EOF) {
        graph[u][v] = 1;
        graph[v][u] = 1;
    }

    fclose(fp);
}

void print_result() {
    for (int i = 0; i < MAX_VERTEX; i++) {
        printf("%d ", result[i]);
    }
    printf("\n");
}

void *thread_func(void *arg) {
    int id = *(int *) arg;
    int start = id * (MAX_VERTEX / MAX_THREAD);
    int end = (id + 1) * (MAX_VERTEX / MAX_THREAD) - 1;

    for (int i = start; i <= end; i++) {
        if (!visited[i]) {
            int color_num = 1;
            while (color[color_num] == 1) {
                color_num++;
            }
            color[color_num] = 1;
            result[i] = color_num;
            for (int j = 0; j < MAX_VERTEX; j++) {
                if (graph[i][j] == 1) {
                    visited[j] = 1;
                }
            }
        }
    }
}

int main() {
    init_graph();
    read_graph();

    pthread_t thread_id[MAX_THREAD];
    int thread_arg[MAX_THREAD];

    for (int i = 0; i < MAX_THREAD; i++) {
        thread_arg[i] = i;
        pthread_create(&thread_id[i], NULL, thread_func, &thread_arg[i]);
    }

    for (int i = 0; i < MAX_THREAD; i++) {
        pthread_join(thread_id[i], NULL);
    }

    print_result();

    return 0;
}