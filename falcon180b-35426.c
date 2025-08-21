//Falcon-180B DATASET v1.0 Category: Firewall ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, max_clients = 10, listenfd, client_socket[max_clients], valread, sd;
    struct sockaddr_in address, client_address[max_clients];
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 3);
    listenfd = socket(AF_INET, SOCK_STREAM, 0);
    if (listenfd < 0) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < max_clients; i++) {
        client_socket[i] = 0;
    }

    while (1) {
        printf("Waiting for connections...\n");
        socklen_t addr_size;
        struct sockaddr client_addr;
        addr_size = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addr_size);
        if (newsockfd < 0) {
            printf("accept failed\n");
            exit(EXIT_FAILURE);
        }

        if (client_socket[0] == 0) {
            client_socket[0] = newsockfd;
        } else {
            for (int i = 0; i < max_clients; i++) {
                if (client_socket[i] == 0) {
                    client_socket[i] = newsockfd;
                    break;
                }
            }
        }

        printf("New connection established\n");
        fcntl(newsockfd, F_SETFL, O_NONBLOCK);
    }

    return 0;
}