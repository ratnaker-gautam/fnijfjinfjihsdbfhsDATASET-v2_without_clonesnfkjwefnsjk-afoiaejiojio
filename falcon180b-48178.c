//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

#define MAX_NODE 1000
#define MAX_EDGE 10000
#define MAX_THREAD 10

typedef struct {
    int id;
    char name[100];
    int degree;
    int *adj_list;
} Node;

Node nodes[MAX_NODE];
int num_nodes = 0;

typedef struct {
    int src;
    int dest;
} Edge;

Edge edges[MAX_EDGE];
int num_edges = 0;

void *thread_func(void *arg) {
    int thread_id = *(int *) arg;
    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < num_nodes; i++) {
        if (nodes[i].degree == 0) {
            nodes[i].degree = 1;
            break;
        }
    }

    for (int i = 0; i < num_edges; i++) {
        if (edges[i].src == thread_id) {
            nodes[edges[i].dest].degree--;
        } else if (edges[i].dest == thread_id) {
            nodes[edges[i].src].degree--;
        }
    }

    printf("Thread %d finished\n", thread_id);
}

int main() {
    int thread_id = 0;
    int num_threads = 0;
    char input[100];

    printf("Enter the number of nodes: ");
    scanf("%d", &num_nodes);

    for (int i = 0; i < num_nodes; i++) {
        printf("Enter the name of node %d: ", i+1);
        scanf("%s", nodes[i].name);
        nodes[i].id = i+1;
        nodes[i].degree = 0;
        nodes[i].adj_list = (int *) malloc(sizeof(int) * num_nodes);
        memset(nodes[i].adj_list, 0, sizeof(int) * num_nodes);
    }

    printf("Enter the number of edges: ");
    scanf("%d", &num_edges);

    for (int i = 0; i < num_edges; i++) {
        printf("Enter the source node of edge %d: ", i+1);
        scanf("%d", &edges[i].src);
        printf("Enter the destination node of edge %d: ", i+1);
        scanf("%d", &edges[i].dest);
        nodes[edges[i].src].degree++;
        nodes[edges[i].dest].degree++;
    }

    printf("Enter the number of threads: ");
    scanf("%d", &num_threads);

    pthread_t threads[MAX_THREAD];

    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &thread_id);
        thread_id++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_nodes; i++) {
        printf("Node %s has degree %d\n", nodes[i].name, nodes[i].degree);
    }

    return 0;
}