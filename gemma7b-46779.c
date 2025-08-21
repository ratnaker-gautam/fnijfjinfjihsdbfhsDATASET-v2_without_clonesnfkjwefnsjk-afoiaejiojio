//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <string.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, port, n, bytes_read;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Connect to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.1");
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Send a ping message
    char ping_message[] = "PING!";
    write(sockfd, ping_message, sizeof(ping_message));

    // Receive the server's response
    bytes_read = read(sockfd, buffer, BUFFER_SIZE);
    if (bytes_read < 0) {
        perror("Error reading from socket");
        exit(1);
    }

    // Print the server's response
    printf("Server's response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}