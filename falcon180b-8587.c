//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main(int argc, char *argv[])
{
    int client_socket;
    struct sockaddr_in server_addr;
    char buffer[1024];
    int addrlen = sizeof(server_addr);

    // Create socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket == -1)
    {
        printf("Error creating socket\n");
        return 1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    // Connect to server
    if (connect(client_socket, (struct sockaddr *)&server_addr, addrlen) == -1)
    {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send message to server
    send(client_socket, "Hello, server!", strlen("Hello, server! "), 0);

    // Receive message from server
    memset(buffer, 0, sizeof(buffer));
    if (recv(client_socket, buffer, sizeof(buffer), 0) == -1)
    {
        printf("Error receiving message from server\n");
        return 1;
    }
    printf("Message from server: %s\n", buffer);

    // Close socket
    close(client_socket);
    return 0;
}