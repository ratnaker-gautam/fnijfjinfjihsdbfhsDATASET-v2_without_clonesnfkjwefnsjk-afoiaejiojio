//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>

#define PORT 8080
#define BACKLOG 10

int main(int argc, char *argv[]) {
    struct sockaddr_in serv_addr;
    int sockfd, newsockfd, portno;
    struct sockaddr_in cli_addr;
    int n;
    char buffer[1024];

    if (argc!= 2) {
        fprintf(stderr, "usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up address struct
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to local address and port
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, BACKLOG);
    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept connection from client
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t*) &n);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection from %s:%d established.\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while ((n = read(newsockfd, buffer, sizeof(buffer))) > 0) {
            printf("Received data from client: %s\n", buffer);
            send(newsockfd, buffer, n, 0);
        }

        close(newsockfd);
    }

    return 0;
}