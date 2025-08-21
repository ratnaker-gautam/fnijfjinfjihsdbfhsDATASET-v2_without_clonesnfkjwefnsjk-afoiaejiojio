//Falcon-180B DATASET v1.0 Category: Networking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUF_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];
    int addrlen, opt = 1;
    int max_clients = 5;
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (master_socket == 0) {
        die("socket failed");
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        die("setsockopt");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(9090);

    if (bind(master_socket, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        die("bind failed");
    }

    if (listen(master_socket, max_clients) < 0) {
        die("listen");
    }

    while (1) {
        addrlen = sizeof(cli_addr);
        newsockfd = accept(master_socket, (struct sockaddr *)&cli_addr, &addrlen);

        if (newsockfd < 0) {
            die("accept");
        }

        printf("New connection on socket %d\n", newsockfd);

        while (1) {
            memset(buffer, 0, BUF_SIZE);
            if (recv(newsockfd, buffer, BUF_SIZE, 0) <= 0) {
                close(newsockfd);
                printf("Connection closed by client\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(newsockfd, buffer, strlen(buffer), 0) < 0) {
                close(newsockfd);
                printf("Connection closed by server\n");
                break;
            }
        }
    }

    close(master_socket);

    return 0;
}