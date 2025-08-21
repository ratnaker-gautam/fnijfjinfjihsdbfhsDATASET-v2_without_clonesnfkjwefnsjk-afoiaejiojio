//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX 10

typedef struct Node {
    char data;
    struct Node* next;
} Node;

void initializeMaze(Node** head) {
    *head = NULL;
    for (int i = 0; i < MAX; i++) {
        *head = malloc(sizeof(Node));
        (*head)->data = 'A' + i;
        (*head)->next = NULL;
        head = &((*head)->next);
    }
}

void findRoute(Node* head) {
    char** maze = malloc(MAX * MAX * sizeof(char*));
    for (int i = 0; i < MAX; i++) {
        maze[i] = malloc(MAX * sizeof(char));
        for (int j = 0; j < MAX; j++) {
            maze[i][j] = ' ';
        }
    }

    int x = 0, y = 0, target = 9;
    maze[x][y] = 'S';
    maze[target][target] = 'T';

    drawMaze(maze);

    int direction = 0;
    while (x != target || y != target) {
        switch (direction) {
            case 0:
                y++;
                break;
            case 1:
                x++;
                break;
            case 2:
                y--;
                break;
            case 3:
                x--;
                break;
        }

        if (maze[x][y] == 'W') {
            direction = (direction + 1) % 4;
        } else {
            maze[x][y] = 'P';
        }
    }

    drawMaze(maze);

    free(maze);
}

void drawMaze(char** maze) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%c ", maze[i][j]);
        }
        printf("\n");
    }
}

int main() {
    Node* head = NULL;
    initializeMaze(&head);
    findRoute(head);

    return 0;
}