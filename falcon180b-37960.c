//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS];
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];
    char buffer[BUFFER_SIZE];
    int max_clients = 0;
    int i, j, new_socket, addrlen;

    srand(time(NULL));
    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, 5);

    printf("Server listening on port 12345\n");

    while (1) {
        printf("Waiting for client connections...\n");
        addrlen = sizeof(client_addr[0]);
        new_socket = accept(server_socket, (struct sockaddr *)&client_addr[0], &addrlen);

        if (new_socket == -1) {
            perror("accept");
        } else {
            printf("Client connected: %s:%d\n", inet_ntoa(client_addr[0].sin_addr), ntohs(client_addr[0].sin_port));

            for (i = 0; i < max_clients; i++) {
                if (client_socket[i] == 0) {
                    client_socket[i] = new_socket;
                    printf("Assigned socket %d to client %d\n", new_socket, i+1);
                    break;
                }
            }

            if (i == max_clients) {
                printf("Maximum number of clients reached\n");
                close(new_socket);
            } else {
                max_clients++;
            }
        }
    }

    return 0;
}