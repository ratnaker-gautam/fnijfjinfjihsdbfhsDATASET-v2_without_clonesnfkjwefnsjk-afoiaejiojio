//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if(server_socket == -1)
    {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Create an INADDR_ANY socket to bind it to all network interfaces
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(12345);

    // Bind the server_socket to the address
    if(bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) == -1)
    {
        perror("Binding error");
        exit(EXIT_FAILURE);
    }

    // Listen to the server_socket for incoming connections
    listen(server_socket, 5);
    printf("Server is waiting for connections...\n");

    // Accept connections
    struct sockaddr_in client_address;
    socklen_t client_size = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_size);
    if(client_socket == -1)
    {
        perror("Accepting connection error");
        exit(EXIT_FAILURE);
    }

    // Receive messages from the client
    char message[1024];
    bzero(message, 1024);
    int message_length = recv(client_socket, message, 1024, 0);
    if(message_length == -1)
    {
        perror("Receiving message error");
        exit(EXIT_FAILURE);
    }
    printf("Message received: %s\n", message);

    // Send a response back to the client
    bzero(message, 1024);
    strcat(message, "Server: Hello Client!\n");
    message_length = send(client_socket, message, strlen(message), 0);
    if(message_length == -1)
    {
        perror("Sending message error");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(client_socket);
    close(server_socket);

    return 0;
}