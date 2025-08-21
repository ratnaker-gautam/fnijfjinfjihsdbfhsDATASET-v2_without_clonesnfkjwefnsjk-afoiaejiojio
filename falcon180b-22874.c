//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

int main(int argc, char *argv[]) {
    int opt = 1;
    int master_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (master_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(master_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    fd_set master_fds, read_fds;
    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    FD_SET(master_socket, &master_fds);
    int max_sd = master_socket;

    while (1) {
        read_fds = master_fds;
        if (select(max_sd + 1, &read_fds, NULL, NULL, NULL) == -1) {
            printf("Error with select()\n");
            exit(1);
        }

        for (int i = 0; i <= max_sd; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == master_socket) {
                    struct sockaddr_in client_addr;
                    socklen_t addr_len = sizeof(client_addr);
                    int new_socket = accept(master_socket, (struct sockaddr *)&client_addr, &addr_len);

                    if (new_socket == -1) {
                        printf("Error accepting connection\n");
                        exit(1);
                    }

                    FD_SET(new_socket, &master_fds);
                    max_sd = new_socket;
                    printf("New client connected on socket %d\n", new_socket);
                } else {
                    char buffer[1024];
                    int bytes_received = recv(i, buffer, sizeof(buffer), 0);

                    if (bytes_received <= 0) {
                        close(i);
                        FD_CLR(i, &master_fds);
                        printf("Client disconnected on socket %d\n", i);
                    } else {
                        buffer[bytes_received] = '\0';
                        printf("Received message from client on socket %d: %s\n", i, buffer);
                    }
                }
            }
        }
    }

    return 0;
}