//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen, len, i, valread;
    char buffer[1000];
    struct sockaddr_in serv_addr, cli_addr;
    char *message = "Welcome to the server!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error in socket creation\n");
        exit(0);
    }

    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error in binding\n");
        exit(0);
    }

    listen(sockfd, 5);
    printf("Server is listening...\n");

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("Error in accept\n");
            exit(0);
        }

        printf("Connection established with client: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        send(newsockfd, message, strlen(message), 0);
        len = strlen(message);
        while ((valread = read(newsockfd, buffer, 1000)) > 0) {
            buffer[valread] = '\0';
            printf("Client message: %s\n", buffer);
        }
        close(newsockfd);
    }

    return 0;
}