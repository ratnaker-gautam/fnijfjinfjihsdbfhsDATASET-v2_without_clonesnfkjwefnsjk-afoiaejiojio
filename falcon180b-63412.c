//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define SERVER_PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addrlen = sizeof(client_addr);
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        error("socket failed");
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error("setsockopt");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(SERVER_PORT);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        error("bind failed");
    }

    if (listen(sockfd, 5) < 0) {
        error("listen");
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &client_addr, &addrlen);
        if (newsockfd < 0) {
            error("accept");
        }

        send(newsockfd, "Welcome to the Cyberpunk TCP/IP Server!\r\n", 45, 0);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            if (recv(newsockfd, buffer, BUFFER_SIZE, 0) <= 0) {
                break;
            }

            printf("Client message: %s", buffer);

            if (strcmp(buffer, "exit") == 0) {
                send(newsockfd, "Goodbye, cyberpunk!\r\n", 23, 0);
                break;
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}