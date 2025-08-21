//Falcon-180B DATASET v1.0 Category: Networking ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1)
        error_handling("socket failed");

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)
        error_handling("bind failed");

    if (listen(listen_socket, BACKLOG) < 0)
        error_handling("listen");

    while (1) {
        new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);
        if (new_socket < 0)
            error_handling("accept");

        char buffer[1024];
        memset(buffer, 0, 1024);

        send(new_socket, "Welcome to the server!\n", strlen("Welcome to the server!\n"), 0);

        while (recv(new_socket, buffer, 1024, 0) > 0) {
            printf("Client message: %s\n", buffer);
            send(new_socket, "Message received!\n", strlen("Message received!\n"), 0);
        }

        close(new_socket);
    }

    return 0;
}

void error_handling(char *message) {
    perror(message);
    exit(0);
}