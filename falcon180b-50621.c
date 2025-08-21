//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_socket, addrlen, new_socket;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    fd_set master_fds, read_fds;

    FD_ZERO(&master_fds);
    FD_ZERO(&read_fds);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));

    listen(server_socket, MAX_CLIENTS);

    FD_SET(server_socket, &master_fds);
    max_socket = server_socket;

    while (1) {
        read_fds = master_fds;

        select(max_socket + 1, &read_fds, NULL, NULL, NULL);

        for (int i = 0; i <= max_socket; i++) {
            if (FD_ISSET(i, &read_fds)) {
                if (i == server_socket) {
                    addrlen = sizeof(client_addr[0]);
                    new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], (socklen_t*)&addrlen);

                    if (new_socket > max_socket) {
                        max_socket = new_socket;
                    }

                    FD_SET(new_socket, &master_fds);
                } else {
                    memset(buffer, 0, BUFFER_SIZE);
                    recv(i, buffer, BUFFER_SIZE, 0);

                    printf("Client %d sent message: %s\n", i, buffer);

                    for (int j = 0; j <= max_socket; j++) {
                        if (j!= i && FD_ISSET(j, &master_fds)) {
                            send(j, buffer, strlen(buffer), 0);
                        }
                    }
                }
            }
        }
    }

    return 0;
}