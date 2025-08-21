//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, client_socket;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];
    int max_clients = 5;
    int num_clients = 0;
    int client_sockets[5];
    int i;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    puts("Socket created");

    // set server address
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    // bind the server address to the socket
    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(1);
    }

    puts("Server address bound to socket");

    // listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    puts("Server is listening");

    while (1) {
        // accept a new connection
        clilen = sizeof(client);
        newsockfd = accept(sockfd, (struct sockaddr *)&client, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(1);
        }

        puts("New connection accepted");

        // check for maximum number of clients
        if (num_clients == max_clients) {
            printf("Maximum number of clients reached\n");
            close(newsockfd);
            continue;
        }

        // add new client to array of clients
        client_sockets[num_clients] = newsockfd;
        num_clients++;

        // send welcome message to new client
        send(newsockfd, "Welcome to the server\n", strlen("Welcome to the server\n"), 0);
    }

    return 0;
}