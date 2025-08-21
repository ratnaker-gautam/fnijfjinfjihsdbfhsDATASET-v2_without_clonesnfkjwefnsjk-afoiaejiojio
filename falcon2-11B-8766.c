//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BACKLOG 5

int main() {
    int server_fd, new_socket, port_number, chars_read, i;
    struct sockaddr_in server_address, client_address;
    socklen_t address_size;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(80);

    if (bind(server_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(server_fd, BACKLOG);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr*)&client_address, &address_size)) < 0) {
            perror("accept failed");
            exit(1);
        }

        if ((chars_read = read(new_socket, &i, sizeof(i))) < 0) {
            perror("read failed");
            exit(1);
        }

        printf("New connection: %s\n", inet_ntoa(client_address.sin_addr));

        if (chars_read > 0) {
            if (chars_read!= sizeof(i)) {
                fprintf(stderr, "Invalid message length\n");
                exit(1);
            }

            if (i == 0) {
                close(new_socket);
                continue;
            }

            printf("Received message: %s\n", &i);
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}