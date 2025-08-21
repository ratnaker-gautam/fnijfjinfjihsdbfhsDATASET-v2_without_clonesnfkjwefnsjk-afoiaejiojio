//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <signal.h>

#define TRUE 1
#define FALSE 0
#define MAX 100

// Global Variables
int listening_socket;
int client_socket;
int opt = TRUE;
char message[MAX];

void sig_handler(int signum) {
    printf("Signal %d caught\n", signum);
    close(listening_socket);
    close(client_socket);
    exit(0);
}

void handle_client(int client_socket) {
    char buffer[MAX];
    while (opt) {
        memset(buffer, 0, MAX);
        if (recv(client_socket, buffer, MAX, 0) <= 0) {
            printf("Client disconnected\n");
            opt = FALSE;
        }
        else {
            printf("Received message: %s\n", buffer);
            strcat(message, buffer);
        }
    }
}

int main() {
    signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);

    listening_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listening_socket == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(listening_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        return 2;
    }

    if (listen(listening_socket, 5) == -1) {
        printf("Error listening on socket\n");
        return 3;
    }

    while (TRUE) {
        int client_socket = accept(listening_socket, NULL, NULL);

        if (client_socket == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("New client connected\n");
        opt = TRUE;
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *) handle_client, (void *) &client_socket);
        pthread_detach(thread_id);
    }

    close(listening_socket);
    return 0;
}