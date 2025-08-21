//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CLIENTS 5
#define PORT 8080

int main() {
    int server_fd, new_fd, bytes_read, n;
    char buffer[1024], client_buffer[1024];
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(struct sockaddr_in);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(struct sockaddr_in)) < 0) {
        perror("Error binding socket");
        return 1;
    }

    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Error listening on socket");
        return 1;
    }

    while (1) {
        new_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_size);

        if (new_fd < 0) {
            perror("Error accepting connection");
            continue;
        }

        printf("Connected by client\n");

        while (1) {
            bytes_read = recv(new_fd, client_buffer, sizeof(client_buffer), 0);

            if (bytes_read < 0) {
                perror("Error reading from client");
                close(new_fd);
                continue;
            }

            printf("Received: %s\n", client_buffer);

            if (strstr(client_buffer, "quit\n")) {
                break;
            }

            send(new_fd, client_buffer, bytes_read, 0);
        }

        close(new_fd);
    }

    close(server_fd);
    return 0;
}