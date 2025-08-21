//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

struct node {
    int id;
    int port;
    char *value;
};

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];
    struct node *node;

    // Initialize the search query
    char *query = " foo";

    // Initialize the search results
    struct node *results = NULL;

    // Initialize the peer-to-peer network
    for (int i = 0; i < 5; i++) {
        node = malloc(sizeof(struct node));
        node->id = i;
        node->port = PORT + i;
        node->value = NULL;

        // Initialize the socket
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket failed");
            exit(1);
        }

        // Set up the server address
        server.sin_family = AF_INET;
        server.sin_addr.s_addr = INADDR_ANY;
        server.sin_port = htons(PORT);

        // Bind the socket to the address and port
        if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
            perror("bind failed");
            exit(1);
        }

        // Listen for incoming connections
        if (listen(sock, 5) < 0) {
            perror("listen failed");
            exit(1);
        }

        // Accept an incoming connection
        conn_sock = accept(sock, (struct sockaddr *)&client, NULL);
        if (conn_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        // Receive the search query from the client
        recv(conn_sock, buffer, BUFFER_SIZE, 0);
        query = buffer;

        // Search the dataset for the query
        search_dataset(node, query);

        // Send the search results back to the client
        send(conn_sock, buffer, BUFFER_SIZE, 0);

        // Close the socket
        close(conn_sock);
    }

    return 0;
}

// Function to search the dataset for the query
void search_dataset(struct node *node, char *query) {
    char *token = strtok(query, " ");
    int i = 0;

    while (token != NULL) {
        // Check if the current node has the token in its value
        if (strstr(node->value, token) != NULL) {
            // If it does, increment the count of occurrences
            node->value = strstr(node->value, token) + strlen(token);
            i++;
        }

        // Move on to the next token
        token = strtok(NULL, " ");
    }

    // If the count of occurrences is greater than 0, send the node's ID and value back to the client
    if (i > 0) {
        char buffer[BUFFER_SIZE];
        sprintf(buffer, "%d %s", node->id, node->value);
        send(node->port, buffer, BUFFER_SIZE, 0);
    }
}