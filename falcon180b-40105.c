//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080

void error_handling(char *message);

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        error_handling("socket failed");
    }

    setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *)&opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error_handling("bind failed");
    }

    if (listen(listen_socket, 5) < 0) {
        error_handling("listen");
    }

    while (TRUE) {
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t *)&addrlen);
        if (client_socket < 0) {
            error_handling("accept");
        }

        char buffer[1024];
        memset(buffer, 0, sizeof(buffer));

        send(client_socket, "Welcome to the server!", strlen("Welcome to the server!"), 0);

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
            if (bytes_received <= 0) {
                break;
            }

            printf("Client: %s\n", buffer);

            send(client_socket, "Server received your message.", strlen("Server received your message."), 0);
        }

        close(client_socket);
    }

    close(listen_socket);
    return 0;
}

void error_handling(char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(1);
}