//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr));
        if (newsockfd < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection from %s on port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, 1024);
            valread = read(newsockfd, buffer, 1024);

            if (valread <= 0) {
                printf("Connection closed by client\n");
                close(newsockfd);
                break;
            }

            printf("Received message: %s", buffer);

            if (strcmp(buffer, "turn on lights") == 0) {
                system("echo 'turn on lights' > /dev/ttyUSB0");
            } else if (strcmp(buffer, "turn off lights") == 0) {
                system("echo 'turn off lights' > /dev/ttyUSB0");
            }

            bzero(buffer, 1024);
        }
    }

    return 0;
}