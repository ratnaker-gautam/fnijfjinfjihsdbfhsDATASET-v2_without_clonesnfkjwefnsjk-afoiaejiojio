//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF 1024

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len;
    char buffer[MAX_BUF];
    int n, i;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // initialize socket address
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // bind socket
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // listen for incoming connections
    listen(sockfd, 3);
    printf("Server listening on port %d\n", ntohs(serv_addr.sin_port));

    // accept incoming connections
    cli_len = sizeof(cli_addr);
    new_fd = accept(sockfd, (struct sockaddr *) &cli_addr, &cli_len);
    if (new_fd < 0) {
        perror("ERROR on accept");
        exit(1);
    }
    printf("Client connected on port %d\n", ntohs(cli_addr.sin_port));

    // receive and print incoming messages
    while (1) {
        bzero(buffer, MAX_BUF);
        n = read(new_fd, buffer, MAX_BUF);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("Received message: %s\n", buffer);
        n = write(new_fd, buffer, n);
        if (n < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }
    }

    // close socket
    close(sockfd);
    return 0;
}