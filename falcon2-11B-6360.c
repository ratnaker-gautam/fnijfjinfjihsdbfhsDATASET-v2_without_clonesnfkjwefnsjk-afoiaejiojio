//Falcon2-11B DATASET v1.0 Category: Graph representation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 10

/*
 * Recursive function to print a graph representation
 * Input:
 *   - array: array of edges
 *   - index: index of the current node
 *   - visited: array of booleans indicating whether a node has been visited
 *   - prev_node: previous node in the current path
 */
void print_graph(int* array, int index, int* visited, int* prev_node) {
    if (index < MAX_SIZE &&!visited[index]) {
        printf("(%d) ", index);
        visited[index] = 1;
        int next_node = array[index];
        if (next_node!= -1) {
            print_graph(array, next_node, visited, prev_node);
        }
        visited[index] = 0;
        if (*prev_node!= -1) {
            printf("->%d", *prev_node);
        }
        printf("\n");
    }
}

int main() {
    int array[MAX_SIZE] = {0};
    int visited[MAX_SIZE] = {0};
    int prev_node = -1;

    // Example graph:
    // 0 -> 1
    // 1 -> 2
    // 2 -> 3
    // 3 -> 4
    // 4 -> 5

    array[0] = 1;
    array[1] = 2;
    array[2] = 3;
    array[3] = 4;
    array[4] = 5;

    print_graph(array, 0, visited, &prev_node);

    return 0;
}