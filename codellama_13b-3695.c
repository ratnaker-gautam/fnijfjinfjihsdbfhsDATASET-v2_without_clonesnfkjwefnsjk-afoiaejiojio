//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFSIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in my_addr, their_addr;
    socklen_t sin_size;
    char buf[BUFSIZE];
    int numbytes;

    /* Create a new TCP socket */
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    /* Construct local address structure */
    memset(&my_addr, 0, sizeof(my_addr));
    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(8000);
    my_addr.sin_addr.s_addr = INADDR_ANY;

    /* Bind the local address structure to the socket */
    if (bind(sockfd, (struct sockaddr *)&my_addr, sizeof(my_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    /* Listen on the socket */
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    /* Accept a connection */
    sin_size = sizeof(their_addr);
    if ((new_fd = accept(sockfd, (struct sockaddr *)&their_addr, &sin_size)) == -1) {
        perror("accept");
        exit(1);
    }

    /* Read from the client */
    while ((numbytes = read(new_fd, buf, BUFSIZE)) > 0) {
        printf("Received %d bytes\n", numbytes);
    }

    /* Send a response */
    if (write(new_fd, "Hello, client!", 14) == -1) {
        perror("write");
        exit(1);
    }

    /* Close the client socket */
    close(new_fd);

    return 0;
}