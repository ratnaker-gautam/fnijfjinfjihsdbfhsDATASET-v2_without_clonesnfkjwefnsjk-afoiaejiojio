//GPT-4o-mini DATASET v1.0 Category: Geometric algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <unistd.h>

#define MAX_VERTICES 100
#define MAX_EDGES 100

typedef struct {
    double x, y;
} Point;

typedef struct {
    Point src;
    Point dest;
} Edge;

typedef struct {
    Point vertices[MAX_VERTICES];
    int vertexCount;
    Edge edges[MAX_EDGES];
    int edgeCount;
} Graph;

// Function to initialize a graph
void initGraph(Graph *g) {
    g->vertexCount = 0;
    g->edgeCount = 0;
}

// Function to add a vertex to the graph
void addVertex(Graph *g, double x, double y) {
    if (g->vertexCount < MAX_VERTICES) {
        g->vertices[g->vertexCount].x = x;
        g->vertices[g->vertexCount].y = y;
        g->vertexCount++;
    } else {
        printf("Vertex limit reached.\n");
    }
}

// Function to add an edge between two vertices
void addEdge(Graph *g, int srcIndex, int destIndex) {
    if (g->edgeCount < MAX_EDGES && srcIndex < g->vertexCount && destIndex < g->vertexCount) {
        g->edges[g->edgeCount].src = g->vertices[srcIndex];
        g->edges[g->edgeCount].dest = g->vertices[destIndex];
        g->edgeCount++;
    } else {
        printf("Cannot add edge: either limit reached or indices out of bounds.\n");
    }
}

// Function to calculate the distance between two points
double distance(Point p1, Point p2) {
    return sqrt(pow(p2.x - p1.x, 2) + pow(p2.y - p1.y, 2));
}

// Function to detect intersection between two line segments
bool doIntersect(Point p1, Point q1, Point p2, Point q2) {
    // Calculate the orientations
    double o1 = (q1.y - p1.y) * (p2.x - p1.x) - (q1.x - p1.x) * (p2.y - p1.y);
    double o2 = (q1.y - p1.y) * (q2.x - p1.x) - (q1.x - p1.x) * (q2.y - p1.y);
    double o3 = (q2.y - p2.y) * (p1.x - p2.x) - (q2.x - p2.x) * (p1.y - p2.y);
    double o4 = (q2.y - p2.y) * (q1.x - p2.x) - (q2.x - p2.x) * (q1.y - p2.y);

    // General case
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;

    return false; // Does not intersect
}

// Function to compute the total perimeter of the graph edges
double totalPerimeter(Graph *g) {
    double perimeter = 0.0;
    for (int i = 0; i < g->edgeCount; i++) {
        perimeter += distance(g->edges[i].src, g->edges[i].dest);
    }
    return perimeter;
}

// Function to visualize the graph (in a simple text-based form)
void visualizeGraph(Graph *g) {
    printf("Cyber City Graph:\n");
    
    for (int i = 0; i < g->vertexCount; i++) {
        printf("Vertex %d: (%.2f, %.2f)\n", i, g->vertices[i].x, g->vertices[i].y);
    }
    
    for (int i = 0; i < g->edgeCount; i++) {
        printf("Edge %d: from Vertex %d (%.2f, %.2f) to Vertex %d (%.2f, %.2f)\n", 
               i, 
               i, 
               g->edges[i].src.x, 
               g->edges[i].src.y, 
               i + 1, 
               g->edges[i].dest.x, 
               g->edges[i].dest.y);
    }
    
    double perimeter = totalPerimeter(g);
    printf("Total Perimeter: %.2f\n", perimeter);
}

int main() {
    Graph g;
    initGraph(&g);

    // Defining a set of vertices in the dark alleys of Cyber City
    addVertex(&g, 1.0, 1.0); 
    addVertex(&g, 4.0, 1.0);
    addVertex(&g, 4.0, 3.0);
    addVertex(&g, 1.0, 3.0);
    addVertex(&g, 2.5, 4.0);

    // Connecting vertices with edges
    addEdge(&g, 0, 1);
    addEdge(&g, 1, 2);
    addEdge(&g, 2, 3);
    addEdge(&g, 3, 0);
    addEdge(&g, 1, 4);
    
    // Visualizing the Cyber City graph
    visualizeGraph(&g);
    
    // Check for intersections
    if (doIntersect(g.edges[0].src, g.edges[0].dest, g.edges[1].src, g.edges[1].dest)) {
        printf("Alert! Intersection detected between edges.\n");
    } else {
        printf("No intersection between edges.\n");
    }

    return 0;
}