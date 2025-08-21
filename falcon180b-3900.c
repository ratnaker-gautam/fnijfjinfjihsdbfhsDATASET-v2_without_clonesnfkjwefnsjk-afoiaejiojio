//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int n;
    int portno = 8080;
    int addrlen = sizeof(cli_addr);
    int len = sizeof(cli_addr);

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // check for errors
    if (sockfd < 0) {
        printf("Socket creation failed\n");
        exit(1);
    }

    // set up server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // bind to address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed\n");
        exit(1);
    }

    // listen for connections
    listen(sockfd, 5);

    // accept connections
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

        // check for errors
        if (newsockfd < 0) {
            printf("Accept failed\n");
            exit(1);
        }

        printf("Connection accepted\n");

        // send welcome message
        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // receive message from client
        n = recv(newsockfd, buffer, sizeof(buffer), 0);

        // check for errors
        if (n <= 0) {
            printf("Receive failed\n");
            exit(1);
        }

        // print received message
        printf("Received message: %s\n", buffer);

        // close connection
        close(newsockfd);
    }

    return 0;
}