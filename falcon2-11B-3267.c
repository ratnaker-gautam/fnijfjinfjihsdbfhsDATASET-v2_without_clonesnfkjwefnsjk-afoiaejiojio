//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/time.h>

#define PORT 110

int main() {
    struct sockaddr_in server;
    int socket_fd, num_bytes_read, num_bytes_written;
    char buffer[1024];

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (bind(socket_fd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    listen(socket_fd, 5);

    while (1) {
        struct sockaddr_in client;
        socklen_t client_len = sizeof(client);
        int new_socket_fd = accept(socket_fd, (struct sockaddr*)&client, &client_len);
        if (new_socket_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        if (fcntl(new_socket_fd, F_SETFL, O_NONBLOCK) == -1) {
            perror("fcntl");
            exit(EXIT_FAILURE);
        }

        printf("Connected by client with address: %s\n", inet_ntoa(client.sin_addr));

        while (1) {
            num_bytes_read = read(new_socket_fd, buffer, sizeof(buffer));
            if (num_bytes_read < 0) {
                perror("read");
                exit(EXIT_FAILURE);
            }

            if (num_bytes_read == 0) {
                break;
            }

            num_bytes_written = write(new_socket_fd, buffer, num_bytes_read);
            if (num_bytes_written < 0) {
                perror("write");
                exit(EXIT_FAILURE);
            }
        }

        close(new_socket_fd);
    }

    close(socket_fd);
    return 0;
}