//Gemma-7B DATASET v1.0 Category: Network Ping Test ; Style: mind-bending
#include <stdio.h>
#include <sys/socket.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, n, i, j, k, l, m, n_sent, n_recv, ping_time, status, server_port = 8888;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, htons(6));
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Connect to the server
    server_addr.sin_port = htons(server_port);
    server_addr.sin_family = AF_INET;
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    // Send a ping message
    n_sent = send(sockfd, "PING", 5, 0);
    if (n_sent < 0) {
        perror("Error sending ping message");
        return 1;
    }

    // Receive the ping reply
    n_recv = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n_recv < 0) {
        perror("Error receiving ping reply");
        return 1;
    }

    // Print the ping reply
    printf("Received ping reply: %s\n", buffer);

    // Calculate the ping time
    ping_time = atoi(buffer);
    printf("Ping time: %d milliseconds\n", ping_time);

    // Close the socket
    close(sockfd);

    return 0;
}