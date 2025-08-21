//GPT-4o-mini DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include <arpa/inet.h>

#define GRID_SIZE 10
#define PORT 8080
#define MAX_NODES 5

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point goal;
    int cost;
    int heuristic;
} Node;

typedef struct {
    Point parent;
    int g_cost;
    int f_cost;
} PathNode;

char grid[GRID_SIZE][GRID_SIZE];
int start_x, start_y;

int heuristic(Point a, Point b) {
    return abs(a.x - b.x) + abs(a.y - b.y);
}

void initialize_grid() {
    // Randomly populate grid with 0s and 1s (0 = walkable, 1 = wall)
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            grid[i][j] = (rand() % 5 == 0) ? 1 : 0; // 20% chance to be a wall
        }
    }
}

void print_grid() {
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            printf("%d ", grid[i][j]);
        }
        printf("\n");
    }
}

int is_valid(Point p) {
    return (p.x >= 0 && p.x < GRID_SIZE && p.y >= 0 && p.y < GRID_SIZE && grid[p.x][p.y] == 0);
}

void astar(Point start, Point goal) {
    // A* algorithm implementation
    PathNode open_set[GRID_SIZE * GRID_SIZE];
    int open_set_size = 0;
    int closed_set[GRID_SIZE][GRID_SIZE] = {0};

    PathNode start_node = { .parent = start, .g_cost = 0, .f_cost = heuristic(start, goal) };
    open_set[open_set_size++] = start_node;

    while (open_set_size > 0) {
        // Find the node with the lowest f_cost
        int lowest_index = 0;
        for (int i = 1; i < open_set_size; i++) {
            if ((open_set[i].g_cost + heuristic(open_set[i].parent, goal)) < 
                (open_set[lowest_index].g_cost + heuristic(open_set[lowest_index].parent, goal))) {
                lowest_index = i;
            }
        }

        PathNode current_node = open_set[lowest_index];
        Point current_point = current_node.parent;

        // Remove current_node from open_set
        open_set[lowest_index] = open_set[open_set_size - 1];
        open_set_size--;

        if (current_point.x == goal.x && current_point.y == goal.y) {
            printf("Path found from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
            return;
        }

        closed_set[current_point.x][current_point.y] = 1;

        // Generate neighbors (4-directionally)
        Point neighbors[4] = { {current_point.x+1, current_point.y}, {current_point.x-1, current_point.y}, 
                                {current_point.x, current_point.y+1}, {current_point.x, current_point.y-1} };

        for (int i = 0; i < 4; i++) {
            Point neighbor = neighbors[i];

            if (is_valid(neighbor) && !closed_set[neighbor.x][neighbor.y]) {
                PathNode neighbor_node;
                neighbor_node.parent = neighbor;
                neighbor_node.g_cost = current_node.g_cost + 1; // assuming uniform cost

                // Check if this is worth adding to the open set
                int existed = 0;
                for (int j = 0; j < open_set_size; j++) {
                    if (open_set[j].parent.x == neighbor.x && open_set[j].parent.y == neighbor.y) {
                        existed = 1;
                        if (neighbor_node.g_cost < open_set[j].g_cost) {
                            open_set[j].g_cost = neighbor_node.g_cost;
                        }
                        break;
                    }
                }

                if (!existed) {
                    open_set[open_set_size++] = neighbor_node;
                }
            }
        }
    }

    printf("No path found from (%d, %d) to (%d, %d)\n", start.x, start.y, goal.x, goal.y);
}

void server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))) {
        Point start, goal;
        read(new_socket, &start, sizeof(Point));
        read(new_socket, &goal, sizeof(Point));
        astar(start, goal);
        close(new_socket);
    }
}

int main() {
    srand(time(NULL));
    initialize_grid();
    print_grid();

    // Setting a random start and goal point
    start_x = rand() % GRID_SIZE;
    start_y = rand() % GRID_SIZE;
    Point start = {start_x, start_y};
    
    Point goal = {rand() % GRID_SIZE, rand() % GRID_SIZE};

    // Starting the server
    server();

    return 0;
}