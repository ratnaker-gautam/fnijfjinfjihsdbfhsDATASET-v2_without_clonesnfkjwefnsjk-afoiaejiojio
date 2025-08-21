//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024

// Global variables
int server_socket;
int client_socket;
struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
char buffer[BUFFER_SIZE];
pthread_t thread_id;

void *handle_client(void *arg) {
    int client_socket = *((int *) arg);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        recv(client_socket, buffer, BUFFER_SIZE, 0);

        if (strcmp(buffer, "on") == 0) {
            system("gpio -g write 17 1");
            printf("Light turned on\n");
        } else if (strcmp(buffer, "off") == 0) {
            system("gpio -g write 17 0");
            printf("Light turned off\n");
        }
    }

    close(client_socket);
    pthread_exit(0);
}

int main() {
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        printf("Error setting socket option\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *) &server_addr, addrlen) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    if (listen(server_socket, 3) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }

    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *) &client_addr, &addrlen);

        printf("New client connected\n");

        pthread_create(&thread_id, NULL, handle_client, (void *) &client_socket);
    }

    close(server_socket);

    return 0;
}