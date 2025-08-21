//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX 100

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, i;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    char *ip;
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error_handling("socket failed");

    // set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt)))
        error_handling("setsockopt");

    // fill in the server information
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // bind the server to an address and port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    // listen for incoming connections
    if (listen(sockfd, 3) < 0)
        error_handling("listen");

    puts("Server is listening...");

    while (1) {
        // accept a connection
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            error_handling("accept");

        inet_ntop(AF_INET, &cli_addr.sin_addr, ip, sizeof(ip));
        printf("New connection from %s\n", ip);

        // send a welcome message to the client
        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        // receive data from the client
        memset(buffer, 0, MAX);
        while (1) {
            bzero(buffer, MAX);
            if (recv(newsockfd, buffer, MAX, 0) <= 0) {
                close(newsockfd);
                break;
            }
            printf("Client sent: %s\n", buffer);
        }
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(1);
}