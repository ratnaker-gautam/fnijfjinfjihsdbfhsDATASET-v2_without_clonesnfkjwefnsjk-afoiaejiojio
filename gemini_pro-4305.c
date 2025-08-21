//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <sys/select.h>
#include <sys/time.h>

#define PORT 5555
#define MAX_CONNECTIONS 10

int main() {
    int sockfd, clientfd, maxfd;
    struct sockaddr_in servaddr, clientaddr;
    fd_set readfds;
    int i, nready;
    char buffer[256];
    socklen_t len;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Initialize the file descriptor set
    FD_ZERO(&readfds);
    FD_SET(sockfd, &readfds);
    maxfd = sockfd;

    // Loop forever, waiting for incoming connections and data
    while (1) {
        // Select the ready file descriptors
        nready = select(maxfd + 1, &readfds, NULL, NULL, NULL);
        if (nready < 0) {
            perror("select");
            return EXIT_FAILURE;
        }

        // Check if there is an incoming connection
        if (FD_ISSET(sockfd, &readfds)) {
            // Accept the incoming connection
            len = sizeof(clientaddr);
            clientfd = accept(sockfd, (struct sockaddr*)&clientaddr, &len);
            if (clientfd < 0) {
                perror("accept");
                return EXIT_FAILURE;
            }

            // Add the new file descriptor to the set
            FD_SET(clientfd, &readfds);
            if (clientfd > maxfd) {
                maxfd = clientfd;
            }
        }

        // Check if there is data on any of the other file descriptors
        for (i = 0; i <= maxfd; i++) {
            if (FD_ISSET(i, &readfds)) {
                // Read the data from the file descriptor
                memset(buffer, 0, sizeof(buffer));
                int n = read(i, buffer, sizeof(buffer));
                if (n < 0) {
                    perror("read");
                    return EXIT_FAILURE;
                } else if (n == 0) {
                    // The client has closed the connection
                    FD_CLR(i, &readfds);
                } else {
                    // Echo the data back to the client
                    write(i, buffer, n);
                }
            }
        }
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}