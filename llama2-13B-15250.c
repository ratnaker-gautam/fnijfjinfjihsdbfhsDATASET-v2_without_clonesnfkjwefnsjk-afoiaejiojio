//LLAMA2-13B DATASET v1.0 Category: Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock1, sock2, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create server socket
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    if (sock1 < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind server socket
    if (bind(sock1, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock1, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // Accept incoming connection
    client_sock = accept(sock1, (struct sockaddr *)&client, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Receive data from client
    recv(client_sock, buffer, 1024, 0);

    // Calculate average of two numbers
    int num1 = atoi(buffer);
    int num2 = atoi(buffer + strlen(buffer));
    int average = (num1 + num2) / 2;

    // Send result back to client
    char result[1024];
    sprintf(result, "%d", average);
    send(client_sock, result, strlen(result), 0);

    // Close sockets
    close(sock1);
    close(client_sock);

    return 0;
}