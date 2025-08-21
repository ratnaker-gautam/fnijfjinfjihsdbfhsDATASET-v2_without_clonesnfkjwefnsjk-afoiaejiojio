//Falcon-180B DATASET v1.0 Category: Networking ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main() {
    int sockfd, newsockfd, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    char *message = "Welcome to the server!";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error_handling("socket failed");

    portno = PORT;

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error_handling("bind failed");

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);
    puts("Waiting for connections...");

    while (1) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (sd < 0)
            error_handling("accept failed");

        puts("New connection!");

        send(sd, message, strlen(message), 0);

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            valread = read(sd, buffer, BUFFER_SIZE);

            if (valread <= 0)
                break;

            for (i = 0; i < valread; i++)
                printf("%c", buffer[i]);
        }

        close(sd);
    }

    return 0;
}