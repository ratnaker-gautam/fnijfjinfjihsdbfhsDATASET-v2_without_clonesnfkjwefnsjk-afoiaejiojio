//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_LINE 1024
#define BUF_SIZE 4096

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUF_SIZE];
    int n, num_bytes;

    // create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // set up the address structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // bind the socket to the port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // listen for incoming connections
    listen(sockfd, 3);

    while (1) {
        clilen = sizeof(cli_addr);

        // accept an incoming connection
        new_fd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_fd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // read the incoming message
        bzero(buffer, BUF_SIZE);
        n = read(new_fd, buffer, BUF_SIZE);
        if (n < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        // print the incoming message
        printf("Received message: %s\n", buffer);

        // send the response back
        num_bytes = send(new_fd, "Hello, client!", 14, 0);
        if (num_bytes < 0) {
            perror("ERROR writing to socket");
            exit(1);
        }

        // close the socket
        close(new_fd);
    }

    return 0;
}