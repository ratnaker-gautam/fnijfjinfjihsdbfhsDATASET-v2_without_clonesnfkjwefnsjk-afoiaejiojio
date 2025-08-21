//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <arpa/inet.h>

#define MAX_NODES 4
#define MAX_MESSAGE_SIZE 1024

struct node {
    int id;
    int num;
    int factorial;
};

int main(int argc, char *argv[]) {
    int sock[MAX_NODES];
    struct node nodes[MAX_NODES];
    char message[MAX_MESSAGE_SIZE];

    // Initialize nodes
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        nodes[i].num = i * 2;
        nodes[i].factorial = 1;
    }

    // Create sockets
    for (int i = 0; i < MAX_NODES; i++) {
        sock[i] = socket(AF_INET, SOCK_STREAM, 0);
    }

    // Start nodes
    for (int i = 0; i < MAX_NODES; i++) {
        if (fork() == 0) {
            close(sock[i]);
            // Do computation
            nodes[i].factorial = calculate_factorial(nodes[i].num);
            // Send result to other nodes
            send(sock[i], &nodes[i].factorial, sizeof(int), 0);
            exit(0);
        }
    }

    // Receive results from other nodes
    for (int i = 0; i < MAX_NODES; i++) {
        recv(sock[i], &message, MAX_MESSAGE_SIZE, 0);
        printf("Node %d: %d\n", nodes[i].id, message);
    }

    return 0;
}

int calculate_factorial(int num) {
    int factorial = 1;
    for (int i = 1; i <= num; i++) {
        factorial *= i;
    }
    return factorial;
}