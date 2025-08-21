//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_SIZE 1024

int main() {
    // Create a listening socket
    int listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the socket address
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(listenfd, 10) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        int connfd = accept(listenfd, (struct sockaddr *)NULL, NULL);
        if (connfd == -1) {
            perror("accept");
            continue;
        }

        // Handle the connection
        char buf[MAX_SIZE];
        int n;
        while ((n = read(connfd, buf, MAX_SIZE)) > 0) {
            // Process the request
            char *host = strstr(buf, "Host: ");
            if (host) {
                host += strlen("Host: ");
                char *end = strchr(host, '\n');
                if (end) {
                    *end = '\0';
                }

                // Connect to the remote server
                int remotefd = socket(AF_INET, SOCK_STREAM, 0);
                if (remotefd == -1) {
                    perror("socket");
                    break;
                }

                struct sockaddr_in remoteaddr;
                memset(&remoteaddr, 0, sizeof(remoteaddr));
                remoteaddr.sin_family = AF_INET;
                remoteaddr.sin_addr.s_addr = inet_addr(host);
                remoteaddr.sin_port = htons(80);

                if (connect(remotefd, (struct sockaddr *)&remoteaddr, sizeof(remoteaddr)) == -1) {
                    perror("connect");
                    break;
                }

                // Send the request to the remote server
                write(remotefd, buf, n);

                // Read the response from the remote server
                char remotebuf[MAX_SIZE];
                int remote_n;
                while ((remote_n = read(remotefd, remotebuf, MAX_SIZE)) > 0) {
                    // Send the response to the client
                    write(connfd, remotebuf, remote_n);
                }

                // Close the connection to the remote server
                close(remotefd);
            }
        }

        // Close the connection to the client
        close(connfd);
    }

    // Close the listening socket
    close(listenfd);

    return EXIT_SUCCESS;
}