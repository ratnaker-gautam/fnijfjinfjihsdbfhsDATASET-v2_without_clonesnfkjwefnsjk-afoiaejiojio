//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 9000
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    int sockfd, n, bytes_received;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
    {
        perror("Error creating socket");
        return -1;
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    server_addr.sin_port = htons(SERVER_PORT);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
    {
        perror("Error connecting to the server");
        return -1;
    }

    // Send data to the server
    strcpy(buffer, "Hello from client");
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0)
    {
        perror("Error sending data to the server");
        return -1;
    }

    // Receive data from the server
    bytes_received = read(sockfd, buffer, BUFFER_SIZE);
    if (bytes_received < 0)
    {
        perror("Error receiving data from the server");
        return -1;
    }

    // Print the data received from the server
    printf("Received data from the server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}