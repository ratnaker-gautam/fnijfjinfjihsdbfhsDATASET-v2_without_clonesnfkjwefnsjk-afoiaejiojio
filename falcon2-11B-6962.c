//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char **argv) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr;
    char buf[256];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept incoming connection
    printf("Waiting for incoming connection...\n");
    while ((new_fd = accept(sockfd, NULL, NULL)) > 0) {
        printf("Incoming connection from %s on port %d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

        // Receive data from client
        while (recv(new_fd, buf, sizeof(buf), 0) > 0) {
            printf("Received data: %s\n", buf);

            // Send response back to client
            snprintf(buf, sizeof(buf), "Thank you for connecting!\n");
            if (send(new_fd, buf, strlen(buf), 0) < 0) {
                perror("send");
                exit(EXIT_FAILURE);
            }
        }

        // Close connection
        printf("Closing connection to %s on port %d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));
        close(new_fd);
    }

    // Close socket
    close(sockfd);

    return 0;
}