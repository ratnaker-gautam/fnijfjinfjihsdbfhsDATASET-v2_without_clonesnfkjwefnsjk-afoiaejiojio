//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno, newsockfd, valread, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int i = 0;
    char *host = "localhost";
    char *port = "25";
    char *email = "test@example.com";

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(port));

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t*) &n);

        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (strcmp(email, buffer) == 0) {
            printf("Email received: %s\n", buffer);
            close(newsockfd);
            break;
        }
    }

    close(sockfd);
    return 0;
}