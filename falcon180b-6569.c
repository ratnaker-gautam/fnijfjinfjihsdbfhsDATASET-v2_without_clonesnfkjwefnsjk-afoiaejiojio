//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 100

int main(int argc, char *argv[]) {
    int socket_fd, new_socket, addrlen, client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (socket_fd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    puts("socket created");

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    addrlen = sizeof(server_addr);

    if (bind(socket_fd, (struct sockaddr *)&server_addr, addrlen) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    puts("bind done");

    if (listen(socket_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("server is listening");

    while (1) {
        new_socket = accept(socket_fd, (struct sockaddr *)&client_addr, &addrlen);

        if (new_socket < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("new connection with %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            bzero(buffer, MAX);
            recv(new_socket, buffer, MAX, 0);

            if (strcmp(buffer, "bye") == 0) {
                printf("client %s:%d said bye\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
                break;
            }

            send(new_socket, buffer, strlen(buffer), 0);
        }

        close(new_socket);
    }

    return 0;
}