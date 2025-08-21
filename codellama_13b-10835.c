//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: random
/*
 * TCP/IP Programming Example
 *
 * This program demonstrates how to create a simple TCP/IP connection
 * and send a message to a server.
 *
 * Author: [Your Name]
 * Date: [Today's Date]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main()
{
    // Create a TCP/IP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send a message to the server
    char message[] = "Hello, server!";
    if (send(sock, message, strlen(message), 0) < 0) {
        printf("Error sending message\n");
        return 1;
    }

    // Receive the server's response
    char buffer[1024];
    if (recv(sock, buffer, 1024, 0) < 0) {
        printf("Error receiving response\n");
        return 1;
    }

    // Print the server's response
    printf("Received response: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}