//Falcon-180B DATASET v1.0 Category: Networking ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int fd;
int listening_socket;
int client_sockets[MAX_CLIENTS];
int client_socket_count = 0;
struct sockaddr_in server_addr;
struct sockaddr_in client_addr[MAX_CLIENTS];
char buffer[BUFFER_SIZE];

void *handle_client(void *socket) {
    int client_socket = *(int *) socket;
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Client %d: %s\n", client_socket, buffer);
        for (int i = 0; i < client_socket_count; i++) {
            if (client_sockets[i]!= client_socket) {
                send(client_sockets[i], buffer, strlen(buffer), 0);
            }
        }
    }
    close(client_socket);
    client_socket_count--;
}

int main() {
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        printf("Error creating socket!\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(5000);

    if (bind(fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket!\n");
        return 1;
    }

    if (listen(fd, MAX_CLIENTS) == -1) {
        printf("Error listening on socket!\n");
        return 1;
    }

    puts("Server is listening on port 5000...");

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(fd, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Server: %s\n", buffer);
        for (int i = 0; i < client_socket_count; i++) {
            if (client_sockets[i]!= fd) {
                send(client_sockets[i], buffer, strlen(buffer), 0);
            }
        }
    }

    close(fd);
    return 0;
}