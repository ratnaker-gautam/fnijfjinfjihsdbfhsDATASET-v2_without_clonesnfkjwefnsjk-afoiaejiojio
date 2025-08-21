//Falcon2-11B DATASET v1.0 Category: Networking ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
    int socket_fd, port_no, new_socket_fd, new_socket_addrlen;
    struct sockaddr_in server_addr, client_addr;

    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Failed to bind socket\n");
        return 1;
    }

    if (listen(socket_fd, 3) == -1) {
        printf("Failed to listen on socket\n");
        return 1;
    }

    while (1) {
        if ((new_socket_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &new_socket_addrlen)) == -1) {
            printf("Failed to accept connection\n");
            return 1;
        }

        char buffer[1024];
        int num_bytes_read, num_bytes_written;

        while ((num_bytes_read = read(new_socket_fd, buffer, sizeof(buffer))) > 0) {
            num_bytes_written = write(new_socket_fd, buffer, num_bytes_read);
            if (num_bytes_written == -1) {
                printf("Failed to write to socket\n");
                return 1;
            }
        }

        if (num_bytes_read == -1) {
            printf("Failed to read from socket\n");
            return 1;
        }

        close(new_socket_fd);
    }

    close(socket_fd);
    return 0;
}