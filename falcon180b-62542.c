//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888

int listen_socket;
int client_socket;

struct sockaddr_in server_addr;
struct sockaddr_in client_addr;

char buffer[1024];

void *handle_client(void *arg) {
    int client_socket = *(int *) arg;

    while (TRUE) {
        memset(buffer, 0, sizeof(buffer));
        int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Client %d sent: %s\n", client_socket, buffer);
        send(client_socket, buffer, strlen(buffer), 0);
    }

    close(client_socket);
    pthread_exit(0);
}

int main() {
    int opt = TRUE;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (setsockopt(listen_socket, SOL_SOCKET, SO_REUSEADDR, (char *) &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        return 1;
    }

    if (bind(listen_socket, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(listen_socket, 10) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    printf("Server is listening on port %d\n", PORT);

    while (TRUE) {
        client_socket = accept(listen_socket, (struct sockaddr *) &client_addr, (socklen_t *) &addrlen);
        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
    }

    close(listen_socket);
    return 0;
}