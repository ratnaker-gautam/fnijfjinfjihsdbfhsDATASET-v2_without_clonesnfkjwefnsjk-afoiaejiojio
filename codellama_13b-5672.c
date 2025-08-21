//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: real-life
/*
 * Client-Server Application Example
 *
 * This program demonstrates a simple client-server application where the client sends
 * a message to the server and the server responds with a message.
 *
 * Compile with: gcc client.c server.c -o client_server
 *
 * Usage: ./client_server
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main()
{
    int sockfd;
    char buffer[256];
    struct sockaddr_in serv_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        perror("Error creating socket");
        exit(1);
    }

    // Set up server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting to server");
        exit(1);
    }

    // Send message to server
    printf("Enter message: ");
    fgets(buffer, 256, stdin);
    write(sockfd, buffer, strlen(buffer));

    // Receive message from server
    read(sockfd, buffer, 256);
    printf("Server response: %s", buffer);

    // Close socket
    close(sockfd);

    return 0;
}