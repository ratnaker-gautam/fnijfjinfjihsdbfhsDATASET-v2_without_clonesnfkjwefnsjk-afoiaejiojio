//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE_LENGTH 1024
#define MAX_USERS 10

// Global variables
int num_users = 0;
char users[MAX_USERS][50];
int sock;

void start_server(void) {
    printf("Server started! Listening for connections...\n");

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Server listening...\n");
}

void handle_connection(int client_sock) {
    printf("New client connection! ID: %d\n", client_sock);

    // Read client message
    char client_message[MAX_LINE_LENGTH];
    read(client_sock, client_message, MAX_LINE_LENGTH);
    printf("Client message: %s\n", client_message);

    // Send a funny response
    char *response = "I'm not a real system administrator, but I play one on the internet! 😂👀";
    send(client_sock, response, strlen(response), 0);

    // Close the connection
    close(client_sock);
}

int main(void) {
    start_server();

    while (1) {
        // Accept an incoming connection
        int client_sock = accept(sock, NULL, NULL);
        handle_connection(client_sock);
    }

    return 0;
}