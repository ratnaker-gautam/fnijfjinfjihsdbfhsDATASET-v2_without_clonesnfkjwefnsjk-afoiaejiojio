//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define MAX 4096
#define TRUE 1
#define FALSE 0

int main(int argc, char *argv[]) {
    int server_socket, client_socket, valread, sd;
    struct sockaddr_in address;
    int opt = 1;
    char buffer[MAX];

    if (argc < 2) {
        printf("Usage:./server_socket <IP_address>\n");
        exit(0);
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("socket created\n");

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("bind done\n");

    if (listen(server_socket, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("waiting for connections\n");

    while (TRUE) {
        sd = accept(server_socket, (struct sockaddr *)&address, sizeof(address));

        if (sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("connection with %s:%d\n", inet_ntoa(address.sin_addr), ntohs(address.sin_port));

        while (TRUE) {
            bzero(buffer, MAX);
            valread = read(sd, buffer, MAX);

            if (valread <= 0) {
                if (valread == 0) {
                    printf("client disconnected\n");
                } else {
                    printf("read error\n");
                }

                close(sd);
                break;
            }

            printf("client message: %s", buffer);
            send(sd, buffer, strlen(buffer), 0);
        }
    }

    close(server_socket);
    return 0;
}