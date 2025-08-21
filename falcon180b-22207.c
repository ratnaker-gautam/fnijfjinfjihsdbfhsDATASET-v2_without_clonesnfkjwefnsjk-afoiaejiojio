//Falcon-180B DATASET v1.0 Category: Networking ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 100

int main() {
    int sockfd, newsockfd, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        sd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("New connection with client on IP %s and Port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, MAX);
            valread = read(sd, buffer, MAX);

            if (valread < 0) {
                perror("read");
                exit(EXIT_FAILURE);
            } else if (valread == 0) {
                printf("Connection closed by client\n");
                close(sd);
                break;
            }

            buffer[valread] = '\0';
            printf("Received message: %s\n", buffer);

            write(sd, buffer, strlen(buffer));
        }
    }

    close(sockfd);
    return 0;
}