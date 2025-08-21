//Gemma-7B DATASET v1.0 Category: Maze Route Finder ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct Node {
    char **data;
    struct Node *next;
} Node;

int main() {
    Node *head = NULL;
    char ***maze = NULL;

    // Create a 2D array to represent the maze
    maze = (char ***)malloc(MAX_SIZE * sizeof(char **));
    for (int i = 0; i < MAX_SIZE; i++) {
        maze[i] = (char **)malloc(MAX_SIZE * sizeof(char *));
        for (int j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = (char *)malloc(MAX_SIZE * sizeof(char));
        }
    }

    // Initialize the maze with the layout
    maze[0][0] = 'S';
    maze[2][2] = 'E';
    maze[1][2] = 'W';
    maze[1][3] = 'E';
    maze[2][3] = 'N';

    // Create the linked list to store the maze route
    head = (Node *)malloc(sizeof(Node));
    head->data = maze;
    head->next = NULL;

    // Find the route in the maze
    findRoute(head, 'S', 'E');

    // Print the route
    printRoute(head);

    // Free the memory allocated for the maze and the linked list
    freeMaze(maze);
    free(head);

    return 0;
}

void findRoute(Node *head, char start, char end) {
    // Traverse the linked list to find the end node
    Node *current = head;
    while (current) {
        // Check if the current node is the end node
        if (current->data[0][0] == start && current->data[2][2] == end) {
            return;
        }

        // Iterate over the children of the current node
        for (int i = 0; i < MAX_SIZE; i++) {
            for (int j = 0; j < MAX_SIZE; j++) {
                // Check if the child node is valid
                if (current->data[i][j] != '#' && current->data[i][j] != 'S') {
                    // Recursively find the route in the child node
                    findRoute(head, current->data[i][j], end);
                }
            }
        }

        current = current->next;
    }
}

void printRoute(Node *head) {
    // Traverse the linked list to print the route
    Node *current = head;
    while (current) {
        // Print the data of the current node
        for (int i = 0; i < MAX_SIZE; i++) {
            for (int j = 0; j < MAX_SIZE; j++) {
                printf("%c ", current->data[i][j]);
            }
            printf("\n");
        }

        current = current->next;
    }
}

void freeMaze(char ***maze) {
    // Free the memory allocated for the maze
    for (int i = 0; i < MAX_SIZE; i++) {
        for (int j = 0; j < MAX_SIZE; j++) {
            free(maze[i][j]);
        }
        free(maze[i]);
    }
    free(maze);
}