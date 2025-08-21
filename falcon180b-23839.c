//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFSIZE 1024

void error_handling(char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char **argv) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFSIZE];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1)
        error_handling("socket failed");

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
        error_handling("bind failed");

    if (listen(listen_socket, BACKLOG) == -1)
        error_handling("listen");

    printf("Medieval HTTP Proxy Server is running on IP Address: %s and Port: %d\n", argv[1], PORT);

    while (1) {
        socklen_t addr_size;
        int new_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);

        if (new_socket == -1)
            error_handling("accept");

        printf("New connection from IP Address: %s and Port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFSIZE);
            int bytes_received = recv(new_socket, buffer, BUFSIZE, 0);

            if (bytes_received <= 0) {
                close(new_socket);
                break;
            }

            send(new_socket, buffer, bytes_received, 0);
        }
    }

    return 0;
}