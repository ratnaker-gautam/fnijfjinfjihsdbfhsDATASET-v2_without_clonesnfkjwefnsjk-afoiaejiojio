//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define PORT "3490"
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;
    int addrlen = sizeof(cli_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Socket creation failed");
        exit(0);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt");
        exit(0);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(atoi(PORT));

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Bind failed");
        exit(0);
    }

    listen(sockfd, 3);
    printf("Server is listening\n");

    while (1) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);

        if (sd < 0) {
            printf("Accept failed");
            exit(0);
        }

        printf("Connection accepted\n");

        while (1) {
            bzero(buffer, BUFFER_SIZE);
            valread = read(sd, buffer, BUFFER_SIZE);

            if (valread <= 0) {
                printf("Disconnected\n");
                close(sd);
                break;
            }

            printf("Received string: %s", buffer);

            send(sd, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}