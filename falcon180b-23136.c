//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_NODES 100
#define MAX_LINKS 1000
#define MAX_THREADS 10

struct node {
    char name[20];
    int id;
    bool visited;
    struct node *links[MAX_LINKS];
    int num_links;
};

struct thread_data {
    struct node *node;
    int thread_id;
};

void *discover_links(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    struct node *node = data->node;
    int thread_id = data->thread_id;

    printf("Thread %d started\n", thread_id);

    for (int i = 0; i < node->num_links; i++) {
        struct node *link = node->links[i];
        if (!link->visited) {
            link->visited = true;
            printf("Thread %d discovered link between %s and %s\n", thread_id, node->name, link->name);
        }
    }

    pthread_exit(NULL);
}

void discover_links_parallel(struct node *nodes, int num_nodes, int num_threads) {
    pthread_t threads[num_threads];
    struct thread_data data[num_threads];

    for (int i = 0; i < num_threads; i++) {
        data[i].node = &nodes[i];
        data[i].thread_id = i;
        pthread_create(&threads[i], NULL, discover_links, &data[i]);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

void add_link(struct node *node1, struct node *node2) {
    node1->links[node1->num_links++] = node2;
    node2->links[node2->num_links++] = node1;
}

int main() {
    struct node nodes[MAX_NODES];
    int num_nodes = 0;

    printf("Enter the number of nodes: ");
    scanf("%d", &num_nodes);

    for (int i = 0; i < num_nodes; i++) {
        printf("Enter the name of node %d: ", i);
        scanf("%s", nodes[i].name);
        nodes[i].id = i;
    }

    printf("Enter the number of links: ");
    scanf("%d", &num_nodes);

    for (int i = 0; i < num_nodes; i++) {
        printf("Enter the ID of the node to link with node %s: ", nodes[i].name);
        int link_id;
        scanf("%d", &link_id);

        struct node *link = &nodes[link_id];
        add_link(nodes + i, link);
    }

    discover_links_parallel(nodes, num_nodes, MAX_THREADS);

    return 0;
}