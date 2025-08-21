//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 5555

int main() {
    int client_socket;
    struct sockaddr_in server_addr;
    socklen_t server_addr_size;
    char buffer[BUFFER_SIZE];

    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send message to server
    strcpy(buffer, "Hello, server!");
    send(client_socket, buffer, strlen(buffer), 0);

    // Receive message from server
    memset(buffer, 0, BUFFER_SIZE);
    server_addr_size = sizeof(server_addr);
    recv(client_socket, buffer, BUFFER_SIZE, 0);
    printf("Message from server: %s\n", buffer);

    // Close socket
    close(client_socket);

    return 0;
}