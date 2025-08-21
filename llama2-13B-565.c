//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct node {
    int id;
    char *name;
    char *value;
};

int main(int argc, char *argv[]) {
    int sock;
    struct node *nodes;
    int num_nodes = 0;

    // Initialize the distributed computing framework
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the distributed computing framework
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Start listening for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Loop indefinitely to handle incoming connections
    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Read data from the client
        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read failed");
            exit(1);
        }

        // Process the data
        char *token = strtok(buffer, ":");
        int node_id = atoi(token);
        token = strtok(NULL, ":");
        char *value = token;

        // Add the node to the list of nodes
        nodes = realloc(nodes, (num_nodes + 1) * sizeof(struct node));
        nodes[num_nodes].id = node_id;
        nodes[num_nodes].name = value;
        num_nodes++;

        // Send the data to all other nodes
        for (int i = 0; i < num_nodes; i++) {
            if (i != node_id) {
                char *message = malloc(sizeof(char) * 1024);
                sprintf(message, "%d:%s", node_id, value);
                send(i == 0 ? client_sock : sock, message, strlen(message), 0);
            }
        }
    }

    return 0;
}