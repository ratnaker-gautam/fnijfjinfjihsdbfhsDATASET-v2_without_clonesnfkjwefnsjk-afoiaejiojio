//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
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
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        conn_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (conn_sock < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection accepted from client IP address %s and port %d...\n",
               inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        // Read data from the client
        read(conn_sock, buffer, 256);
        printf("Client message: %s\n", buffer);

        // Handle errors
        if (conn_sock == -1) {
            perror("read failed");
            exit(1);
        }

        // Send a response back to the client
        char *message = "Hello, client!";
        send(conn_sock, message, strlen(message), 0);

        // Close the connection
        close(conn_sock);
    }

    return 0;
}