//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>
#include <complex.h>
#include <tgmath.h>

#define MAX_VERTS 1000
#define MAX_EDGES 2000

typedef struct {
    int x, y;
} Vertex;

typedef struct {
    int u, v;
} Edge;

int numVertices, numEdges;
Vertex *vertices;
Edge *edges;

void addEdge(int u, int v) {
    edges[numEdges++] = (Edge) {.u = u,.v = v};
}

int main() {
    numVertices = 0;
    numEdges = 0;

    int currVert = 0;
    int currEdge = 0;

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Vertex") == 0) {
            Vertex *vert = &vertices[currVert++];
            double x, y;
            sscanf(input, "%*s %lf %lf", &x, &y);
            vert->x = x;
            vert->y = y;
        } else if (strcmp(token, "Edge") == 0) {
            Edge *edge = &edges[currEdge++];
            int u, v;
            sscanf(input, "%*s %d %d", &u, &v);
            edge->u = u;
            edge->v = v;
        }
    }

    for (int i = 0; i < numVertices; i++) {
        printf("Vertex %d: (%lf, %lf)\n", i, vertices[i].x, vertices[i].y);
    }

    for (int i = 0; i < numEdges; i++) {
        printf("Edge %d: (%d, %d)\n", i, edges[i].u, edges[i].v);
    }

    return 0;
}