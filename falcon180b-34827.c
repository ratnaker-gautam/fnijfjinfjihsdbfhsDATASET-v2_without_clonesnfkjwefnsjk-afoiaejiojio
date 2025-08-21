//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 1000
#define MAX_LINES 10000

struct node {
    char name[20];
    float x, y;
    int id;
};

struct line {
    int start, end;
    float length;
};

int num_nodes = 0, num_lines = 0;
struct node nodes[MAX_NODES];
struct line lines[MAX_LINES];

void read_nodes(FILE *fp) {
    char line[100];
    while (fgets(line, 100, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_nodes >= MAX_NODES) {
                printf("Error: Too many nodes.\n");
                exit(1);
            }
            strcpy(nodes[num_nodes].name, token);
            token = strtok(NULL, " ");
            nodes[num_nodes].x = atof(token);
            token = strtok(NULL, " ");
            nodes[num_nodes].y = atof(token);
            nodes[num_nodes].id = num_nodes;
            num_nodes++;
            token = strtok(NULL, " ");
        }
    }
}

void read_lines(FILE *fp) {
    char line[100];
    while (fgets(line, 100, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (num_lines >= MAX_LINES) {
                printf("Error: Too many lines.\n");
                exit(1);
            }
            lines[num_lines].start = atoi(token);
            token = strtok(NULL, " ");
            lines[num_lines].end = atoi(token);
            lines[num_lines].length = sqrt(pow(nodes[lines[num_lines].start].x - nodes[lines[num_lines].end].x, 2) + pow(nodes[lines[num_lines].start].y - nodes[lines[num_lines].end].y, 2));
            num_lines++;
            token = strtok(NULL, " ");
        }
    }
}

void print_nodes() {
    for (int i = 0; i < num_nodes; i++) {
        printf("%s (%d): (%f, %f)\n", nodes[i].name, nodes[i].id, nodes[i].x, nodes[i].y);
    }
}

void print_lines() {
    for (int i = 0; i < num_lines; i++) {
        printf("Line %d: Start node %d (%s), End node %d (%s), Length %.2f\n", i, lines[i].start, nodes[lines[i].start].name, lines[i].end, nodes[lines[i].end].name, lines[i].length);
    }
}

int main() {
    FILE *fp;
    fp = fopen("network.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open file.\n");
        exit(1);
    }
    read_nodes(fp);
    read_lines(fp);
    fclose(fp);
    print_nodes();
    print_lines();
    return 0;
}