//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 1000
#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX];
    int num_clients = 0;
    int client_socket[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    clilen = sizeof(cli_addr);

    while (1) {
        puts("Waiting for connections...");

        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&clilen);

        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        num_clients++;

        client_socket[num_clients - 1] = newsockfd;

        printf("Connection from client %d\n", num_clients);

        fgets(buffer, MAX, stdin);

        for (i = 0; i < num_clients; i++) {
            send(client_socket[i], buffer, strlen(buffer), 0);
        }
    }

    return 0;
}