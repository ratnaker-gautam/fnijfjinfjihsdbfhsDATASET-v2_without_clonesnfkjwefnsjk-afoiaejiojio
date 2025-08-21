//MISTRAL-7B DATASET v1.0 Category: Graph Coloring Problem ; Style: irregular
#define MAX_VERTICES 100
#define MAX_COLOR 7

typedef struct {
    int vertex;
    int color;
} Node;

Node graph[MAX_VERTICES];
int num_vertices = 0;
int num_edges = 0;

void add_edge(int v1, int v2) {
    graph[num_vertices].vertex = v1;
    graph[num_vertices++].color = -1;

    graph[num_vertices].vertex = v2;
    graph[num_vertices++].color = v1;

    num_edges++;
}

int is_safe(int v, int c) {
    for (int i = 0; i < num_vertices; i++) {
        if (graph[i].vertex == v) continue;
        if (graph[i].color == c) return 0;
        if (abs(graph[i].vertex - v) == 1 && abs(graph[i].color - c) <= 1) return 0;
    }
    return 1;
}

int graph_coloring(int m) {
    int c = 0;

    for (int i = 0; i < num_vertices; i++) {
        if (graph[i].color == -1) {
            for (int j = 0; j < m; j++) {
                if (is_safe(graph[i].vertex, j)) {
                    graph[i].color = j;
                    c++;
                    if (c == num_vertices) return 1;
                    break;
                }
            }
            if (c == num_vertices) return -1; // no solution
            c--;
        }
    }
    return 1;
}

int main() {
    add_edge(0, 1); add_edge(0, 2); add_edge(1, 2); add_edge(1, 4);
    add_edge(2, 3); add_edge(3, 4); add_edge(3, 5); add_edge(4, 5);

    int m = 3;
    int result = graph_coloring(m);

    if (result == 1) {
        printf("Graph Coloring Success!\n");
        for (int i = 0; i < num_vertices; i++) {
            printf("Vertex %d is colored with %d\n", graph[i].vertex, graph[i].color);
        }
    } else {
        printf("Graph Coloring Failed!\n");
    }

    return 0;
}