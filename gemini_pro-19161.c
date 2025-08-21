//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void handle_connection(int sockfd) {
    char buffer[1024];
    int n;

    while ((n = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        if (strstr(buffer, "HTTP/1.1 403 Forbidden") != NULL) {
            close(sockfd);
            return;
        } else {
            send(sockfd, buffer, n, 0);
        }
    }
}

void firewall(int sockfd) {
    struct sockaddr_in client_addr;
    socklen_t client_addr_len;
    int new_sockfd;

    while ((new_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len)) >= 0) {
        handle_connection(new_sockfd);
    }
}

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    firewall(sockfd);
    close(sockfd);

    return EXIT_SUCCESS;
}