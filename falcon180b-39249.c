//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int master_socket, addrlen, new_socket, client_socket[30];
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;
    int max_clients = 30;
    int client_count = 0;
    char buffer[1024];

    if ((master_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(master_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(master_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(master_socket, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("Server is running...");

    while (true) {
        addrlen = sizeof(client_addr);
        if ((new_socket = accept(master_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        for (int i = 0; i < max_clients; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                client_count++;
                break;
            }
        }

        if (client_count >= max_clients) {
            send(new_socket, "Server is full. Please try again later.", strlen("Server is full. Please try again later."), 0);
            close(new_socket);
        }
    }

    return 0;
}