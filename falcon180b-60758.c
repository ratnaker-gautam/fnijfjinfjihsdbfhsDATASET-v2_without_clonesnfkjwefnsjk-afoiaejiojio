//Falcon-180B DATASET v1.0 Category: Networking ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <poll.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port 8080\n");

    struct pollfd clients[MAX_CLIENTS];
    int num_clients = 0;

    while (1) {
        int poll_count = poll(clients, num_clients, -1);
        if (poll_count == -1) {
            printf("Error polling sockets\n");
            exit(1);
        }

        for (int i = 0; i < num_clients; i++) {
            if (clients[i].revents & POLLIN) {
                char buffer[BUFFER_SIZE];
                memset(buffer, 0, BUFFER_SIZE);

                int bytes_received = recv(clients[i].fd, buffer, BUFFER_SIZE, 0);
                if (bytes_received <= 0) {
                    close(clients[i].fd);
                    clients[i].fd = -1;
                    num_clients--;
                    continue;
                }

                printf("Client %d sent message: %s\n", i + 1, buffer);

                for (int j = 0; j < num_clients; j++) {
                    if (j!= i && clients[j].fd!= -1) {
                        send(clients[j].fd, buffer, bytes_received, 0);
                    }
                }
            }
        }

        if (poll_count > 0) {
            for (int i = 0; i < num_clients; i++) {
                if (clients[i].revents & POLLIN) {
                    continue;
                }

                int client_socket = accept(server_socket, NULL, NULL);
                if (client_socket == -1) {
                    printf("Error accepting connection\n");
                    exit(1);
                }

                clients[i].fd = client_socket;
                clients[i].events = POLLIN;
                num_clients++;

                printf("Client %d connected\n", i + 1);
            }
        }
    }

    return 0;
}