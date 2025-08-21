//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Step 1: Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Step 2: Bind the socket to an address and port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Step 3: Listen for incoming connections
    if (listen(sockfd, 10) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Step 4: Accept an incoming connection
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    int connfd = accept(sockfd, (struct sockaddr *) &cliaddr, &clilen);
    if (connfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Step 5: Communicate with the client
    char buffer[1024];
    while (1) {
        // Read data from the client
        int n = read(connfd, buffer, sizeof(buffer));
        if (n == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        } else if (n == 0) {
            // Client has closed the connection
            break;
        }

        // Process the data
        printf("Received data from client: %s\n", buffer);

        // Send data back to the client
        n = write(connfd, buffer, n);
        if (n == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Step 6: Close the connection
    close(connfd);
    close(sockfd);

    return 0;
}