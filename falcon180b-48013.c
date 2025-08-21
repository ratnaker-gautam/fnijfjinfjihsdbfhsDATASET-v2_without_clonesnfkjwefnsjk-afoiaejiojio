//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 100
#define PORT 8888
#define SA struct sockaddr

void main() {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    char buffer[1025];
    char *ptr;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char *message = "Welcome to the Wireless Network Scanner!";

    puts("Wireless Network Scanner Initializing...");

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        puts("Error in socket creation");
        exit(1);
    }

    puts("Socket created");

    // set options on socket
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // bind the socket to an address and port
    if (bind(sockfd, (SA *)&serv_addr, sizeof(serv_addr)) < 0) {
        puts("Error in binding");
        exit(1);
    }

    puts("Socket bound to port " + PORT);

    // listen for incoming connections
    listen(sockfd, 5);
    puts("Waiting for connections...");

    // accept a connection
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (SA *)&cli_addr, &clilen);
    if (newsockfd < 0) {
        puts("Error in accepting");
        exit(1);
    }

    puts("Connection accepted");

    // send welcome message
    send(newsockfd, message, strlen(message), 0);

    // receive data from client
    while (1) {
        bzero(buffer, 1025);
        valread = read(newsockfd, buffer, 1024);
        if (valread <= 0) {
            puts("Error in reading");
            exit(1);
        }
        buffer[valread] = '\0';
        ptr = strtok(buffer, " ");
        while (ptr!= NULL) {
            printf("%s\n", ptr);
            ptr = strtok(NULL, " ");
        }
    }

    // close sockets
    close(newsockfd);
    close(sockfd);
}