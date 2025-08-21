//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BACKLOG 10
#define BUF_SIZE 1024

int main() {
    int sfd, cfd, n;
    struct sockaddr_in saddr, caddr;
    socklen_t caddr_len;
    char buf[BUF_SIZE];

    // Create a socket for listening for incoming connections.
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the socket address for the listening socket.
    memset(&saddr, 0, sizeof(saddr));
    saddr.sin_family = AF_INET;
    saddr.sin_addr.s_addr = htonl(INADDR_ANY);
    saddr.sin_port = htons(8080);

    // Bind the socket to the address.
    if (bind(sfd, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections.
    if (listen(sfd, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection.
    caddr_len = sizeof(caddr);
    cfd = accept(sfd, (struct sockaddr *)&caddr, &caddr_len);
    if (cfd == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Read data from the connected client.
    while ((n = read(cfd, buf, BUF_SIZE)) > 0) {
        // Do something with the data.
        printf("Received %d bytes of data: %s\n", n, buf);

        // Write data back to the client.
        if (write(cfd, buf, n) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    // Close the connection.
    close(cfd);
    close(sfd);

    return EXIT_SUCCESS;
}