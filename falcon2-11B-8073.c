//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, new_socket, port_num;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];
    int addr_len = sizeof(struct sockaddr_in);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr));

    listen(server_fd, 5);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len);

        printf("New connection from: %s, port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            bzero(buffer, 256);
            recv(new_socket, buffer, 255, 0);

            printf("Received: %s\n", buffer);

            if (strncmp(buffer, "quit", 4) == 0) {
                break;
            }

            send(new_socket, "ACK", 3, 0);
        }

        close(new_socket);
    }

    close(server_fd);

    return 0;
}