//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 3000
#define BUFFER_SIZE 1024

int main()
{
    int clientSocket;
    struct sockaddr_in serverAddress;
    char buffer[BUFFER_SIZE];

    // Initialize the client socket
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientSocket < 0)
    {
        printf("Error creating the client socket\n");
        exit(EXIT_FAILURE);
    }

    // Set the server address
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(PORT);
    serverAddress.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(clientSocket, (struct sockaddr *)&serverAddress, sizeof(serverAddress)) < 0)
    {
        printf("Error connecting to the server\n");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    strcpy(buffer, "Hello from the client");
    if (send(clientSocket, buffer, strlen(buffer), 0) < 0)
    {
        printf("Error sending message to the server\n");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the server
    if (recv(clientSocket, buffer, BUFFER_SIZE, 0) < 0)
    {
        printf("Error receiving message from the server\n");
        exit(EXIT_FAILURE);
    }

    // Print the message received from the server
    printf("Message received from the server: %s\n", buffer);

    // Close the client socket
    close(clientSocket);

    return 0;
}