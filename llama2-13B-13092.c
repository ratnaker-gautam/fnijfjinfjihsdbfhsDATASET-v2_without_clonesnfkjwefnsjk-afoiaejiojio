//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define NODE_COUNT 5
#define PORT 8080

struct node {
    int sock;
    char name[50];
};

int main(int argc, char *argv[]) {
    // Create nodes
    struct node nodes[NODE_COUNT];
    for (int i = 0; i < NODE_COUNT; i++) {
        nodes[i].sock = socket(AF_INET, SOCK_STREAM, 0);
        printf("Creating node %d...\n", i);
        if (nodes[i].sock < 0) {
            perror("Error creating socket");
            exit(1);
        }
        // Set node name
        snprintf(nodes[i].name, sizeof(nodes[i].name), "Node %d", i);
        // Connect nodes
        connect(nodes[i].sock, (struct sockaddr *)&nodes[i].name, sizeof(nodes[i].name));
    }

    // Central node
    struct node central = {
        .sock = socket(AF_INET, SOCK_STREAM, 0),
        .name = "Central"
    };
    connect(central.sock, (struct sockaddr *)&central.name, sizeof(central.name));

    // Start error reporting
    for (int i = 0; i < NODE_COUNT; i++) {
        printf("Node %d reporting errors...\n", i);
        // Simulate errors
        if (i % 2 == 0) {
            // Report errors to central node
            send(nodes[i].sock, "Error: Node is not functioning properly\n", 30, 0);
        } else {
            // Report errors to all nodes
            sendto(nodes[i].sock, "Error: Node is not functioning properly\n", 30, 0, (struct sockaddr *)&central.name, sizeof(central.name));
        }
    }

    // Central node aggregates errors
    while (1) {
        // Receive errors from nodes
        char buffer[50];
        recv(central.sock, buffer, 50, 0);
        printf("Central node received error: %s\n", buffer);
        // Aggregate errors
        if (strstr(buffer, "Error: Node is not functioning properly")) {
            printf("Node %d is not functioning properly\n", atoi(buffer + 11));
        }
    }

    return 0;
}