//Falcon-180B DATASET v1.0 Category: Percolation Simulator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100 // number of nodes
#define P 0.5 // probability of connection
#define D 0.5 // probability of staying connected
#define MAX_TRIALS 10000 // maximum number of trials

int top = 0; // top of the stack
int stack[N]; // stack to keep track of visited nodes
int visited[N]; // array to keep track of visited nodes
int num_visited = 0; // number of visited nodes
int num_trials = 0; // number of trials

void init() {
    for (int i = 0; i < N; i++) {
        visited[i] = 0;
    }
}

void push(int node) {
    if (top == N) {
        printf("Stack overflow!\n");
        exit(1);
    }
    stack[++top] = node;
}

int pop() {
    if (top == 0) {
        printf("Stack underflow!\n");
        exit(1);
    }
    return stack[top--];
}

int is_visited(int node) {
    return visited[node];
}

void visit(int node) {
    visited[node] = 1;
    num_visited++;
}

int is_connected(int node1, int node2) {
    return (visited[node1] && visited[node2]);
}

void percolate() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            push(i);
            while (!is_connected(pop(), i)) {
                visit(pop());
            }
        }
    }
}

int main() {
    init();
    percolate();
    printf("Number of visited nodes: %d\n", num_visited);
    printf("Number of trials: %d\n", num_trials);
    return 0;
}