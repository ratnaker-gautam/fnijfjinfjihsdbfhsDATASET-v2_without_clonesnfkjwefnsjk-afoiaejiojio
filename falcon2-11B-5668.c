//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char *argv[])
{
    // Create a socket
    int sockfd;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Prepare the sockaddr_in structure
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(5000);

    // Bind the socket to a specific address
    if (bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0)
    {
        perror("Error binding socket");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);
    printf("Server waiting for connection...\n");

    // Accept a new connection
    int client_socket = accept(sockfd, NULL, NULL);
    if (client_socket < 0)
    {
        perror("Error accepting connection");
        exit(1);
    }

    // Send a message to the client
    char message[] = "Hello, client!";
    send(client_socket, message, strlen(message), 0);

    // Close the client socket
    close(client_socket);

    // Clean up
    close(sockfd);
    return 0;
}