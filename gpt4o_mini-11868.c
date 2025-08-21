//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

#define ROW 10
#define COL 10
#define INF 999999

typedef struct {
    int x;
    int y;
} Node;

typedef struct {
    Node* data;
    int size;
    int capacity;
} MinHeap;

typedef struct {
    int f, g, h;
    bool walkable;
    bool closed;
    Node parent;
} Cell;

Cell grid[ROW][COL];

MinHeap* createMinHeap(int capacity) {
    MinHeap* heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->data = (Node*)malloc(capacity * sizeof(Node));
    heap->size = 0;
    heap->capacity = capacity;
    return heap;
}

void insertMinHeap(MinHeap* heap, Node node) {
    heap->data[heap->size] = node;
    int i = heap->size;
    heap->size++;
    
    while (i != 0) {
        int parent = (i - 1) / 2;
        if (grid[heap->data[parent].x][heap->data[parent].y].f > grid[node.x][node.y].f) {
            heap->data[i] = heap->data[parent];
            heap->data[parent] = node;
            i = parent;
        } else {
            break;
        }
    }
}

Node extractMin(MinHeap* heap) {
    if (heap->size <= 0) return (Node){-1, -1};
    Node root = heap->data[0];
    
    if (heap->size > 1) {
        heap->data[0] = heap->data[heap->size - 1];
        heap->size--;
        
        int i = 0;
        while (i < heap->size / 2) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < heap->size && 
                grid[heap->data[left].x][heap->data[left].y].f < grid[heap->data[smallest].x][heap->data[smallest].y].f) {
                smallest = left;
            }
            if (right < heap->size && 
                grid[heap->data[right].x][heap->data[right].y].f < grid[heap->data[smallest].x][heap->data[smallest].y].f) {
                smallest = right;
            }
            if (smallest == i) {
                break;
            }
            Node temp = heap->data[i];
            heap->data[i] = heap->data[smallest];
            heap->data[smallest] = temp;
            i = smallest;
        }
    } else {
        heap->size--;
    }
    return root;
}

bool isValid(Node n) {
    return (n.x >= 0 && n.y >= 0 && n.x < ROW && n.y < COL && grid[n.x][n.y].walkable && !grid[n.x][n.y].closed);
}

int heuristic(Node a, Node b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void aStar(Node start, Node end) {
    MinHeap* openList = createMinHeap(ROW * COL);
    
    grid[start.x][start.y].g = 0;
    grid[start.x][start.y].f = heuristic(start, end);
    
    insertMinHeap(openList, start);
    
    while (openList->size > 0) {
        Node current = extractMin(openList);
        
        if (current.x == end.x && current.y == end.y) {
            printf("Path found!\n");
            return;
        }
        
        grid[current.x][current.y].closed = true;

        for (int dx = -1; dx <= 1; dx++) {
            for (int dy = -1; dy <= 1; dy++) {
                if (abs(dx) + abs(dy) != 1) continue;  // Skip diagonals
                Node neighbor = {current.x + dx, current.y + dy};
                
                if (isValid(neighbor)) {
                    int newG = grid[current.x][current.y].g + 1;
                    if (newG < grid[neighbor.x][neighbor.y].g) {
                        grid[neighbor.x][neighbor.y].g = newG;
                        grid[neighbor.x][neighbor.y].h = heuristic(neighbor, end);
                        grid[neighbor.x][neighbor.y].f = grid[neighbor.x][neighbor.y].g + grid[neighbor.x][neighbor.y].h;
                        grid[neighbor.x][neighbor.y].parent = current;
                        insertMinHeap(openList, neighbor);
                    }
                }
            }
        }
    }
    
    printf("No path found.\n");
}

void initializeGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            grid[i][j].walkable = true;
            grid[i][j].g = INF;
            grid[i][j].f = INF;
            grid[i][j].h = INF;
            grid[i][j].closed = false;
            grid[i][j].parent = (Node){-1, -1};
        }
    }
}

void printGrid() {
    for (int i = 0; i < ROW; i++) {
        for (int j = 0; j < COL; j++) {
            if (!grid[i][j].walkable) {
                printf("X ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    initializeGrid();

    // Configure the grid, here for testing let's block some cells
    grid[3][1].walkable = false;
    grid[3][2].walkable = false;
    grid[3][3].walkable = false;

    Node start = {0, 0};
    Node end = {7, 7};

    printf("Grid:\n");
    printGrid();

    aStar(start, end);

    return 0;
}