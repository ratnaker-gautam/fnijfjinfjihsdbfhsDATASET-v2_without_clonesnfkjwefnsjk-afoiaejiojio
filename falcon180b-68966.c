//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int server_socket, client_sockets[MAX_CLIENTS];
int opt = 1;
struct sockaddr_in server_addr, client_addr;
char buffer[BUFFER_SIZE];

void *handle_client(void *client_socket) {
    int client = *(int *) client_socket;
    char response[BUFFER_SIZE];

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(client, buffer, BUFFER_SIZE, 0);
        printf("Client %d: %s\n", client, buffer);

        if (strcmp(buffer, "light on") == 0) {
            sprintf(response, "Turning on the light for client %d", client);
            send(client, response, strlen(response), 0);
        } else if (strcmp(buffer, "light off") == 0) {
            sprintf(response, "Turning off the light for client %d", client);
            send(client, response, strlen(response), 0);
        }
    }

    close(client);
    pthread_exit(0);
}

int main() {
    int i, client_socket, addrlen;
    pthread_t threads[MAX_CLIENTS];

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == -1) {
        printf("Error creating socket");
        exit(1);
    }

    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket");
        exit(1);
    }

    if (listen(server_socket, 3) == -1) {
        printf("Error listening");
        exit(1);
    }

    printf("Server is listening on port 8080\n");

    while (1) {
        addrlen = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addrlen);

        if (client_socket > 0) {
            printf("Client connected on socket %d\n", client_socket);

            for (i = 0; i < MAX_CLIENTS; i++) {
                if (client_sockets[i] == 0) {
                    client_sockets[i] = client_socket;
                    pthread_create(&threads[i], NULL, handle_client, (void *) &client_socket);
                    break;
                }
            }
        }
    }

    return 0;
}