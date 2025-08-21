//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 12345
#define MAX_CLIENTS 10

pthread_mutex_t diary_mutex = PTHREAD_MUTEX_INITIALIZER;
char diary[10000] = {0};

void *client_handler(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[1024] = {0};

    while (1) {
        // Receive message from client
        recv(client_socket, buffer, sizeof(buffer), 0);

        // If client sends "exit", terminate connection
        if (strcmp(buffer, "exit") == 0) {
            printf("Client disconnected: %d\n", client_socket);
            close(client_socket);
            pthread_exit(NULL);
        }

        // Otherwise, process the message
        else if (strcmp(buffer, "write") == 0) {
            pthread_mutex_lock(&diary_mutex);
            recv(client_socket, buffer, sizeof(buffer), 0);
            strcat(diary, buffer);
            pthread_mutex_unlock(&diary_mutex);
            send(client_socket, "OK", 2, 0);
        }

        else if (strcmp(buffer, "read") == 0) {
            pthread_mutex_lock(&diary_mutex);
            send(client_socket, diary, strlen(diary), 0);
            pthread_mutex_unlock(&diary_mutex);
        }
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    pthread_t client_threads[MAX_CLIENTS];
    int client_count = 0;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for client connections
    if (listen(server_socket, MAX_CLIENTS) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Accept client connection
        client_addr_len = sizeof(client_addr);
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        // Create new thread to handle client
        if (client_count < MAX_CLIENTS) {
            pthread_create(&client_threads[client_count], NULL, client_handler, &client_socket);
            client_count++;
            printf("New client connected: %d\n", client_socket);
        }

        else {
            send(client_socket, "Server full", 11, 0);
            close(client_socket);
        }
    }

    // Close server socket
    close(server_socket);

    return 0;
}