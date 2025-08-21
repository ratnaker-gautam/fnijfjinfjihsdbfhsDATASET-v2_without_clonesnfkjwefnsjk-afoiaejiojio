//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

struct client_info {
    int sock;
    char name[20];
};

int main() {
    int server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_sock, MAX_CLIENTS) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is running on port %d\n", SERVER_PORT);

    struct client_info clients[MAX_CLIENTS];
    int num_clients = 0;

    while (1) {
        fd_set read_fds;
        FD_ZERO(&read_fds);

        for (int i = 0; i < num_clients; i++) {
            FD_SET(clients[i].sock, &read_fds);
        }

        FD_SET(server_sock, &read_fds);
        int max_fd = server_sock;

        select(max_fd + 1, &read_fds, NULL, NULL, NULL);

        for (int i = 0; i < num_clients; i++) {
            if (FD_ISSET(clients[i].sock, &read_fds)) {
                char buffer[BUFFER_SIZE];
                memset(buffer, 0, BUFFER_SIZE);

                int bytes_received = recv(clients[i].sock, buffer, BUFFER_SIZE, 0);
                if (bytes_received <= 0) {
                    close(clients[i].sock);
                    FD_CLR(clients[i].sock, &read_fds);
                    num_clients--;
                    continue;
                }

                buffer[bytes_received] = '\0';
                printf("Client %s sent message: %s\n", clients[i].name, buffer);

                for (int j = 0; j < num_clients; j++) {
                    if (j!= i) {
                        send(clients[j].sock, buffer, strlen(buffer), 0);
                    }
                }
            }
        }

        int new_sock = accept(server_sock, (struct sockaddr *)NULL, NULL);
        if (new_sock!= -1) {
            char name[20];
            sprintf(name, "Client %d", num_clients + 1);

            clients[num_clients].sock = new_sock;
            strcpy(clients[num_clients].name, name);

            FD_SET(clients[num_clients].sock, &read_fds);
            max_fd = max_fd > clients[num_clients].sock? max_fd : clients[num_clients].sock;

            num_clients++;
            printf("Client %s connected\n", name);
        }
    }

    return 0;
}