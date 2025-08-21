//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX 1024

void error(char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX];

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(listen_socket == -1) {
        error("socket failed");
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if(bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("bind failed");
    }

    if(listen(listen_socket, 5) < 0) {
        error("listen");
    }

    printf("Server is listening on port %d\n", PORT);

    while(1) {
        socklen_t addr_size;
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, &addr_size);

        if(client_socket < 0) {
            error("accept");
        }

        printf("Connection with client established\n");

        while(1) {
            bzero(buffer, MAX);
            recv(client_socket, buffer, MAX, 0);

            if(strcmp(buffer, "exit") == 0) {
                break;
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }

        close(client_socket);
    }

    close(listen_socket);

    return 0;
}