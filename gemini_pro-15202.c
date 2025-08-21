//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 4444
#define BUFF_SIZE 256

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <server address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Initialize server address
    struct sockaddr_in server_addr;
    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Keep talking to server
    char buff[BUFF_SIZE];
    while (1) {
        // Read message from server
        bzero(buff, BUFF_SIZE);
        int n = read(sockfd, buff, BUFF_SIZE);
        if (n < 0) {
            perror("read");
            return EXIT_FAILURE;
        }
        if (n == 0) {
            printf("Server closed connection\n");
            break;
        }

        // Print message from server
        printf("Server: %s\n", buff);

        // Read message from user
        bzero(buff, BUFF_SIZE);
        fgets(buff, BUFF_SIZE, stdin);

        // Send message to server
        n = write(sockfd, buff, strlen(buff));
        if (n < 0) {
            perror("write");
            return EXIT_FAILURE;
        }
    }

    // Close socket
    close(sockfd);

    return EXIT_SUCCESS;
}