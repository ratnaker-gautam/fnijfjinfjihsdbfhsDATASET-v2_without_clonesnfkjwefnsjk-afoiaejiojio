//Falcon-180B DATASET v1.0 Category: Firewall ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <pthread.h>

#define MAX_CONNECTIONS 10
#define BUFFER_SIZE 1024

int connections[MAX_CONNECTIONS];
int num_connections = 0;

void *handle_connection(void *arg) {
    int connection = *(int *) arg;
    char buffer[BUFFER_SIZE];
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(connection, buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            break;
        }
        printf("Connection %d received: %s\n", connection, buffer);
    }
    close(connection);
    return NULL;
}

int main() {
    int listening_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (listening_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }
    struct sockaddr_in listening_addr;
    listening_addr.sin_family = AF_INET;
    listening_addr.sin_port = htons(8080);
    listening_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(listening_socket, (struct sockaddr *)&listening_addr, sizeof(listening_addr)) == -1) {
        printf("Error binding socket\n");
        return 1;
    }
    if (listen(listening_socket, MAX_CONNECTIONS) == -1) {
        printf("Error listening on socket\n");
        return 1;
    }
    while (1) {
        int connection = accept(listening_socket, NULL, NULL);
        if (connection == -1) {
            printf("Error accepting connection\n");
            continue;
        }
        if (num_connections >= MAX_CONNECTIONS) {
            close(connection);
            printf("Maximum connections reached\n");
            continue;
        }
        connections[num_connections] = connection;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, handle_connection, (void *)&connections[num_connections]);
        num_connections++;
    }
    close(listening_socket);
    return 0;
}