//Falcon2-11B DATASET v1.0 Category: A* Pathfinding Algorithm ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Node {
    int x;
    int y;
    int g;
    int h;
    int f;
    struct Node *parent;
};

struct Node* find_node(int x, int y, int goal_x, int goal_y) {
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->x = x;
    node->y = y;
    node->g = 0;
    node->h = ((int)sqrt(pow(x - goal_x, 2) + pow(y - goal_y, 2)));
    node->f = node->g + node->h;
    node->parent = NULL;
    return node;
}

void a_star_search(struct Node* start, struct Node* goal) {
    int i, j;
    struct Node* open = (struct Node*)malloc(sizeof(struct Node));
    open->x = start->x;
    open->y = start->y;
    open->g = 0;
    open->h = ((int)sqrt(pow(start->x - goal->x, 2) + pow(start->y - goal->y, 2)));
    open->f = open->g + open->h;
    open->parent = NULL;

    struct Node* closed = (struct Node*)malloc(sizeof(struct Node));
    closed->x = start->x;
    closed->y = start->y;
    closed->g = 0;
    closed->h = ((int)sqrt(pow(start->x - goal->x, 2) + pow(start->y - goal->y, 2)));
    closed->f = closed->g + closed->h;
    closed->parent = NULL;

    struct Node* current = open;

    while (1) {
        if (current == NULL || current->x == goal->x && current->y == goal->y) {
            break;
        }

        if (open->f < closed->f) {
            closed->x = open->x;
            closed->y = open->y;
            closed->g = open->g;
            closed->h = open->h;
            closed->f = closed->g + closed->h;
            closed->parent = open;
        }

        for (i = 0; i < 8; i++) {
            j = (i + 1) % 8;
            int dx = current->x + i - 4;
            int dy = current->y + j - 4;

            if (dx >= 0 && dx < 20 && dy >= 0 && dy < 20) {
                struct Node* neighbour = find_node(dx, dy, goal->x, goal->y);
                if (neighbour!= NULL) {
                    if (neighbour->g == 0 || neighbour->g > current->g + 1) {
                        neighbour->parent = current;
                        neighbour->g = current->g + 1;
                        open = neighbour;
                    }
                }
            }
        }

        closed->x = open->x;
        closed->y = open->y;
        closed->g = open->g;
        closed->h = open->h;
        closed->f = closed->g + closed->h;
        closed->parent = open;

        open = closed;
    }
}

int main() {
    struct Node* start = find_node(10, 10, 15, 15);
    struct Node* goal = find_node(15, 15, 10, 10);
    a_star_search(start, goal);
    printf("Path found!\n");
    return 0;
}