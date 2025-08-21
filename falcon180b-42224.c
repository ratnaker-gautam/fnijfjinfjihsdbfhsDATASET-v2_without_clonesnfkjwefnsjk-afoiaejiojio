//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main() {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    printf("Web server started on port %d\n", PORT);

    fd_set master_set, read_set;
    FD_ZERO(&master_set);
    FD_ZERO(&read_set);

    FD_SET(server_socket, &master_set);
    int max_fd = server_socket;

    while (1) {
        read_set = master_set;
        select(max_fd + 1, &read_set, NULL, NULL, NULL);

        for (int i = 0; i <= max_fd; i++) {
            if (FD_ISSET(i, &read_set)) {
                if (i == server_socket) {
                    struct sockaddr_in client_addr;
                    socklen_t addr_size = sizeof(client_addr);
                    int new_client = accept(server_socket, (struct sockaddr*)&client_addr, &addr_size);

                    if (new_client!= -1) {
                        FD_SET(new_client, &master_set);
                        max_fd = new_client > max_fd? new_client : max_fd;
                    } else {
                        printf("Error accepting client\n");
                    }
                } else {
                    char buffer[BUFFER_SIZE];
                    int bytes_received = recv(i, buffer, BUFFER_SIZE, 0);

                    if (bytes_received > 0) {
                        send(i, buffer, bytes_received, 0);
                    } else {
                        close(i);
                        FD_CLR(i, &master_set);
                    }
                }
            }
        }
    }

    close(server_socket);
    return 0;
}