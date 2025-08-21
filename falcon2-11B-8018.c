//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct node {
    int id;
    int num_links;
    struct node** links;
};

void add_link(struct node** nodes, int* num_nodes, int src_id, int dst_id) {
    if (*num_nodes == 0) {
        printf("No nodes have been added yet.\n");
        return;
    }
    struct node* src = nodes[*num_nodes - 1];
    if (src->id == src_id) {
        printf("Cannot add link to self.\n");
        return;
    }
    struct node* dst = nodes[*num_nodes - 1];
    if (dst->id == dst_id) {
        printf("Cannot add link to self.\n");
        return;
    }
    src->links = (struct node**)realloc(src->links, (src->num_links + 1) * sizeof(struct node*));
    dst->links = (struct node**)realloc(dst->links, (dst->num_links + 1) * sizeof(struct node*));
    src->links[src->num_links] = dst;
    dst->links[dst->num_links] = src;
    src->num_links++;
    dst->num_links++;
    (*num_nodes)++;
}

void print_links(struct node** nodes, int num_nodes) {
    if (num_nodes == 0) {
        printf("No nodes have been added yet.\n");
        return;
    }
    for (int i = 0; i < num_nodes; i++) {
        struct node* node = nodes[i];
        printf("%d -> ", node->id);
        for (int j = 0; j < node->num_links; j++) {
            printf("%d ", node->links[j]->id);
        }
        printf("\n");
    }
}

int main() {
    struct node* nodes[100];
    int num_nodes = 0;
    add_link(&nodes, &num_nodes, 1, 2);
    add_link(&nodes, &num_nodes, 2, 3);
    add_link(&nodes, &num_nodes, 1, 3);
    print_links(nodes, num_nodes);
    return 0;
}