//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_NODES 100
#define MAX_EDGES 200

typedef struct node {
    char name[32];
    int id;
    int degree;
    struct node *edges[MAX_EDGES];
} Node;

typedef struct edge {
    Node *node1;
    Node *node2;
    int weight;
} Edge;

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input-file> <output-file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    Node *nodes[MAX_NODES];
    int num_nodes = 0;

    char line[1024];
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, " \t\n");
        if (token == NULL) {
            continue;
        }

        Node *node1 = NULL;
        Node *node2 = NULL;

        if (num_nodes >= MAX_NODES) {
            printf("Maximum number of nodes reached.\n");
            break;
        }

        node1 = &nodes[num_nodes];
        node1->id = num_nodes++;
        strcpy(node1->name, token);

        while ((token = strtok(NULL, " \t\n"))!= NULL) {
            if (num_nodes >= MAX_NODES) {
                printf("Maximum number of nodes reached.\n");
                break;
            }

            node2 = &nodes[num_nodes];
            node2->id = num_nodes++;
            strcpy(node2->name, token);

            Edge *edge = &node1->edges[node1->degree++];
            edge->node1 = node1;
            edge->node2 = node2;
            edge->weight = 1;
        }
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}