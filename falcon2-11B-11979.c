//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080
#define BUFFER_SIZE 256

int main() {
    int sockfd, valread;
    char buffer[BUFFER_SIZE];
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 3);

    while (1) {
        clilen = sizeof(cli_addr);
        if ((valread = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connected by client with address: %s\n", inet_ntoa(cli_addr.sin_addr));

        while ((valread = recv(sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received: %s\n", buffer);

            if (strcmp(buffer, "on") == 0) {
                printf("Turning light on\n");
                // code to control smart home light
            } else if (strcmp(buffer, "off") == 0) {
                printf("Turning light off\n");
                // code to control smart home light
            } else {
                printf("Invalid command\n");
            }
        }

        close(sockfd);
    }

    return 0;
}