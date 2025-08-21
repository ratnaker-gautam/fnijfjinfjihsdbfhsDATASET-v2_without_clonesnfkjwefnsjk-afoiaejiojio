//Falcon-180B DATASET v1.0 Category: Networking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PORT 8080
#define MAX 1024

void die(const char* msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == 0)
        die("Socket failed");

    puts("Socket created");

    // set socket options
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // set server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // bind socket to address
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        die("Bind failed");

    puts("Socket bound");

    // listen for incoming connections
    if (listen(sockfd, 5) < 0)
        die("Listen failed");

    puts("Socket listening");

    // accept incoming connections
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
        if (newsockfd < 0)
            die("Accept failed");

        puts("Connection accepted");

        // receive data from client
        while (1) {
            bzero(buffer, MAX);
            int n = recv(newsockfd, buffer, MAX, 0);
            if (n <= 0) {
                close(newsockfd);
                break;
            }

            printf("Received data: %s\n", buffer);

            // send data to client
            send(newsockfd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}