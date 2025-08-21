//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock, conn_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[256];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accept an incoming connection
    conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
    if (conn_sock < 0) {
        perror("Accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection accepted from client...\n");

    // Read from the client
    read(conn_sock, buffer, 256);
    printf("Client request: %s\n", buffer);

    // Handle the client request
    if (strcmp(buffer, "GET /status") == 0) {
        char *task = "Task 1: Gather requirements";
        send(conn_sock, task, strlen(task), 0);
    } else if (strcmp(buffer, "GET /start") == 0) {
        char *task = "Task 2: Design the system";
        send(conn_sock, task, strlen(task), 0);
    } else {
        send(conn_sock, "Invalid request", 13, 0);
    }

    // Close the connection
    close(conn_sock);

    return 0;
}