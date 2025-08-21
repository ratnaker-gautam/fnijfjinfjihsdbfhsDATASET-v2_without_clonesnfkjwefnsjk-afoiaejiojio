//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 5

void error_handling(char* message);

int main(int argc, char* argv[]) {
    int listen_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(struct sockaddr_in);

    if ((listen_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(int))) {
        error_handling("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr*)&server_addr, sizeof(struct sockaddr_in)) < 0) {
        error_handling("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, BACKLOG) < 0) {
        error_handling("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        if ((new_socket = accept(listen_socket, (struct sockaddr*)&client_addr, (socklen_t*)&addrlen)) < 0) {
            error_handling("accept");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        bzero(buffer, 1024);
        sprintf(buffer, "Welcome to the server! Your IP address is: %s\n", inet_ntoa(client_addr.sin_addr));
        send(new_socket, buffer, strlen(buffer), 0);

        close(new_socket);
    }

    return 0;
}

void error_handling(char* message) {
    perror(message);
    exit(EXIT_FAILURE);
}