//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10

int main() {
    int server_fd, new_socket, port_num, client_num, addrlen;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    char buffer[1024];
    char *user_input = "Hello, world!";

    if ( ( server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset((char *) &server_addr, '0', sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(10000);

    if ( (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr))) < 0 ) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if ( (listen(server_fd, MAX_CLIENTS)) < 0 ) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        if ( (new_socket = accept(server_fd, (struct sockaddr *) &client_addr, &addrlen)) < 0 ) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if ( (port_num = client_num) < 0 ) {
            perror("getsockname");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s\n", inet_ntoa(client_addr.sin_addr));

        while (1) {
            if ( (recv(new_socket, buffer, sizeof(buffer), 0)) < 0 ) {
                perror("recv");
                exit(EXIT_FAILURE);
            }

            if ( strcmp(buffer, user_input) == 0 ) {
                break;
            } else {
                send(new_socket, buffer, strlen(buffer), 0);
            }
        }

        close(new_socket);
        client_num++;
    }

    return 0;
}