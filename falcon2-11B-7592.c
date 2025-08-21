//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void* handleRequest(void* sockfd) {
    int sockfd2;
    socklen_t len;

    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;

    char buffer[1024];
    int n;

    int client_socket = accept(sockfd, (struct sockaddr*)&cli_addr, &len);
    printf("New client connected: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    len = sizeof(serv_addr);
    if (getpeername(client_socket, (struct sockaddr*)&serv_addr, &len) == -1) {
        perror("getpeername()");
        exit(1);
    }

    while ((n = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        printf("Received: %s\n", buffer);
        send(client_socket, "HTTP/1.1 200 OK\r\n\r\nHello, world!\n", strlen("HTTP/1.1 200 OK\r\n\r\nHello, world!\n"), 0);
    }

    close(client_socket);
    return NULL;
}

int main() {
    int server_socket;
    int port = 8080;
    int opt = 1;

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(port);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket()");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind()");
        exit(1);
    }

    if (listen(server_socket, 5) == -1) {
        perror("listen()");
        exit(1);
    }

    while (1) {
        void* client_socket = accept(server_socket, (struct sockaddr*)NULL, NULL);
        if (client_socket == NULL) {
            perror("accept()");
            exit(1);
        }

        pthread_t thread;
        pthread_create(&thread, NULL, handleRequest, (void*)client_socket);
        pthread_detach(thread);
    }

    return 0;
}