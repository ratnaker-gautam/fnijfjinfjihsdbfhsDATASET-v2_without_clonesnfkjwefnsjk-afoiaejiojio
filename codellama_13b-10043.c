//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in my_addr, their_addr;
    socklen_t sin_size;
    char buf[BUFSIZ];

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    /* Initialize the server address */
    memset(&my_addr, 0, sizeof(my_addr));
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(8000);
    my_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind the socket to the server address */
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    /* Listen for incoming connections */
    if (listen(sockfd, 10) == -1) {
        perror("listen");
        exit(1);
    }

    printf("Listening on port %d...\n", 8000);

    while (1) {
        sin_size = sizeof(their_addr);
        new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &sin_size);
        if (new_fd == -1) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntop(AF_INET, &their_addr.sin_addr, buf, BUFSIZ), ntohs(their_addr.sin_port));

        /* Receive a message from the client */
        memset(buf, 0, BUFSIZ);
        recv(new_fd, buf, BUFSIZ, 0);

        /* Send a response back to the client */
        send(new_fd, "Hello, client!", 13, 0);

        close(new_fd);
    }

    close(sockfd);

    return 0;
}