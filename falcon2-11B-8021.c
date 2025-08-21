//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

void handle_connection(int sockfd) {
    char buffer[256];
    while (1) {
        bzero(buffer, sizeof(buffer));
        read(sockfd, buffer, sizeof(buffer));
        printf("Received: %s\n", buffer);
    }
}

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    int n;

    // Step 1: Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Step 2: Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    // Step 3: Create a new socket
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &n);
    if (newsockfd < 0) {
        perror("ERROR accepting");
        exit(EXIT_FAILURE);
    }

    // Step 4: Handle the connection
    handle_connection(newsockfd);

    close(newsockfd);
    close(sockfd);

    return 0;
}