//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: excited
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAX_NODES 1000

typedef struct node {
    int id;
    struct node *parent;
    struct node *children[MAX_NODES];
} dungeon_node;

dungeon_node *dungeon_node_create(int id, dungeon_node *parent, int size) {
    dungeon_node *node = malloc(sizeof(dungeon_node));
    node->id = id;
    node->parent = parent;
    node->children[0] = NULL;
    node->children[1] = NULL;
    node->children[2] = NULL;
    node->children[3] = NULL;
    return node;
}

typedef struct dungeon {
    dungeon_node *root;
    dungeon_node *nodes[MAX_NODES];
} dungeon;

dungeon *dungeon_create(int size, dungeon_node *root) {
    dungeon *dungeon = malloc(sizeof(dungeon));
    dungeon->root = root;
    dungeon->nodes[0] = dungeon_node_create(0, root, size);
    dungeon->nodes[1] = dungeon_node_create(1, root, size);
    dungeon->nodes[2] = dungeon_node_create(2, root, size);
    dungeon->nodes[3] = dungeon_node_create(3, root, size);
    return dungeon;
}

void dungeon_print(dungeon *dungeon) {
    dungeon_node *node = dungeon->root;
    dungeon_node *parent = dungeon->root;
    while (node!= NULL) {
        dungeon_node_print(node);
        parent = node;
        node = node->children[0];
    }
}

void dungeon_node_print(dungeon_node *node) {
    printf("Node %d:\n", node->id);
    dungeon_node_print_children(node);
    printf("\n");
}

void dungeon_node_print_children(dungeon_node *node) {
    int i;
    for (i = 0; i < MAX_NODES; i++) {
        if (node->children[i]!= NULL) {
            dungeon_node_print(node->children[i]);
        }
    }
}

void dungeon_generate(dungeon *dungeon) {
    dungeon_node *node = dungeon->root;
    dungeon_node *parent = dungeon->root;
    while (node!= NULL) {
        dungeon_node_generate(node, parent);
        parent = node;
        node = node->children[0];
    }
}

void dungeon_node_generate(dungeon_node *node, dungeon_node *parent) {
    int i;
    int size = node->parent->id + 1;
    for (i = 0; i < MAX_NODES; i++) {
        dungeon_node *child = dungeon_node_create(node->id + 1, node, size);
        if (node->children[i]!= NULL) {
            dungeon_node_generate(node->children[i], child);
        }
    }
}

void dungeon_destroy(dungeon *dungeon) {
    dungeon_node *node = dungeon->root;
    while (node!= NULL) {
        dungeon_node *next = node->children[0];
        free(node);
        node = next;
    }
    free(dungeon);
}

int main() {
    srand(time(NULL));
    dungeon *dungeon = dungeon_create(5, dungeon_node_create(0, NULL, 5));
    dungeon_generate(dungeon);
    dungeon_print(dungeon);
    dungeon_destroy(dungeon);
    return 0;
}