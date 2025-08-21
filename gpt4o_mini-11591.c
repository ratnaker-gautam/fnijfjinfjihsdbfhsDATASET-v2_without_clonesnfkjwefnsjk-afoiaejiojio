//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define GRID_ROWS 10
#define GRID_COLS 10
#define INF 99999

typedef struct {
    int x, y;
} Node;

typedef struct {
    Node* nodes;
    int size;
    int capacity;
} MinHeap;

typedef struct {
    Node parent;
    int g_cost;
    int h_cost;
    int f_cost;
    bool open;
    bool closed;
} NodeInfo;

NodeInfo grid[GRID_ROWS][GRID_COLS];
MinHeap open_list;

void init_min_heap(MinHeap* heap, int capacity) {
    heap->nodes = (Node*)malloc(capacity * sizeof(Node));
    heap->size = 0;
    heap->capacity = capacity;
}

void free_min_heap(MinHeap* heap) {
    free(heap->nodes);
}

void swap(Node* a, Node* b) {
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void insert_min_heap(MinHeap* heap, Node node, int f_cost) {
    if (heap->size == heap->capacity) return;
    heap->nodes[heap->size] = node;
    int i = heap->size;
    while (i > 0 && grid[heap->nodes[i].x][heap->nodes[i].y].f_cost < grid[heap->nodes[(i - 1) / 2].x][heap->nodes[(i - 1) / 2].y].f_cost) {
        swap(&heap->nodes[i], &heap->nodes[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
    heap->size++;
}

Node extract_min(MinHeap* heap) {
    Node min_node = heap->nodes[0];
    heap->size--;
    heap->nodes[0] = heap->nodes[heap->size];
    int i = 0;
    while (true) {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;
        if (left < heap->size && grid[heap->nodes[left].x][heap->nodes[left].y].f_cost < grid[heap->nodes[smallest].x][heap->nodes[smallest].y].f_cost) {
            smallest = left;
        }
        if (right < heap->size && grid[heap->nodes[right].x][heap->nodes[right].y].f_cost < grid[heap->nodes[smallest].x][heap->nodes[smallest].y].f_cost) {
            smallest = right;
        }
        if (smallest == i) break;
        swap(&heap->nodes[i], &heap->nodes[smallest]);
        i = smallest;
    }
    return min_node;
}

int heuristic(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

void a_star(Node start, Node goal) {
    init_min_heap(&open_list, GRID_ROWS * GRID_COLS);
    
    for (int i = 0; i < GRID_ROWS; i++) {
        for (int j = 0; j < GRID_COLS; j++) {
            grid[i][j].g_cost = INF;
            grid[i][j].h_cost = heuristic(i, j, goal.x, goal.y);
            grid[i][j].open = false;
            grid[i][j].closed = false;
        }
    }
    
    grid[start.x][start.y].g_cost = 0;
    grid[start.x][start.y].f_cost = grid[start.x][start.y].h_cost;
    insert_min_heap(&open_list, start, grid[start.x][start.y].f_cost);
    grid[start.x][start.y].open = true;

    while (open_list.size > 0) {
        Node current = extract_min(&open_list);
        grid[current.x][current.y].closed = true;

        if (current.x == goal.x && current.y == goal.y) {
            printf("Reached goal at (%d, %d)\n", goal.x, goal.y);
            free_min_heap(&open_list);
            return;
        }

        int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        for (int d = 0; d < 4; d++) {
            int nx = current.x + directions[d][0];
            int ny = current.y + directions[d][1];

            if (nx < 0 || nx >= GRID_ROWS || ny < 0 || ny >= GRID_COLS || grid[nx][ny].closed) continue;

            int tentative_g_cost = grid[current.x][current.y].g_cost + 1;

            if (!grid[nx][ny].open || tentative_g_cost < grid[nx][ny].g_cost) {
                grid[nx][ny].g_cost = tentative_g_cost;
                grid[nx][ny].h_cost = heuristic(nx, ny, goal.x, goal.y);
                grid[nx][ny].f_cost = grid[nx][ny].g_cost + grid[nx][ny].h_cost;

                if (!grid[nx][ny].open) {
                    Node neighbor = {nx, ny};
                    insert_min_heap(&open_list, neighbor, grid[nx][ny].f_cost);
                    grid[nx][ny].open = true;
                }
            }
        }
    }
    printf("No path found!\n");
    free_min_heap(&open_list);
}

int main() {
    Node start = {0, 0};
    Node goal = {9, 9};

    a_star(start, goal);
    return 0;
}