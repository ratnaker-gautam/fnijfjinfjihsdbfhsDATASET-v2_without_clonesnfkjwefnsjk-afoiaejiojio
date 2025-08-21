//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CLIENTS 10
#define MAX_REQUEST_SIZE 1024

typedef struct {
    int sockfd;
    char hostname[NI_MAXHOST];
    struct sockaddr_in client_addr;
} client_t;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    char *hostname = argv[1];

    client_t clients[MAX_CLIENTS];
    int num_clients = 0;

    int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(hostname);
    serv_addr.sin_port = htons(8080);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind");
        return 1;
    }

    if (listen(listen_fd, MAX_CLIENTS) == -1) {
        perror("listen");
        return 1;
    }

    while (1) {
        int client_fd = accept(listen_fd, (struct sockaddr *)&clients[num_clients].client_addr, (socklen_t *)&clients[num_clients].sockfd);
        if (client_fd == -1) {
            perror("accept");
            return 1;
        }

        num_clients++;

        char request[MAX_REQUEST_SIZE];
        int request_len = recv(client_fd, request, MAX_REQUEST_SIZE, 0);
        if (request_len <= 0) {
            close(client_fd);
            continue;
        }

        printf("Received request: %s\n", request);

        // Make a request to the real server
        char response[MAX_REQUEST_SIZE];
        int response_len = send(client_fd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n", 46, 0);
        if (response_len < 0) {
            perror("send");
            close(client_fd);
            continue;
        }

        response_len = recv(client_fd, response, MAX_REQUEST_SIZE, 0);
        if (response_len <= 0) {
            close(client_fd);
            continue;
        }

        printf("Sending response: %s\n", response);

        // Send the response back to the client
        if (send(client_fd, response, response_len, 0)!= response_len) {
            perror("send");
            close(client_fd);
            continue;
        }

        close(client_fd);
    }

    return 0;
}