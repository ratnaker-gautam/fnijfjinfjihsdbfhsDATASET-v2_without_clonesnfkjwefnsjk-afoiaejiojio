//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define BUFFER_SIZE 1024
#define CONFIG_FILE "config.cfg"

int client_count = 0;
int clients[10];

void *handle_client(void *arg);
void broadcast_message(char *message, int sender_socket);
int load_configuration(int *port, int *max_clients);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int port, max_clients;

    if (load_configuration(&port, &max_clients) == -1) {
        return -1;
    }

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Unable to create socket");
        return -1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Bind failed");
        close(server_socket);
        return -1;
    }

    listen(server_socket, max_clients);
    printf("Server listening on port %d...\n", port);

    socklen_t addr_size = sizeof(client_addr);
    while (client_count < max_clients) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket == -1) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected: %d\n", client_socket);
        clients[client_count++] = client_socket;

        pthread_t tid;
        pthread_create(&tid, NULL, handle_client, &client_socket);
    }

    close(server_socket);
    return 0;
}

void *handle_client(void *arg) {
    int client_socket = *(int *)arg;
    char buffer[BUFFER_SIZE];
    int read_size;

    while ((read_size = recv(client_socket, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[read_size] = '\0';
        printf("Received: %s", buffer);
        broadcast_message(buffer, client_socket);
    }

    close(client_socket);
    return NULL;
}

void broadcast_message(char *message, int sender_socket) {
    for (int i = 0; i < client_count; i++) {
        if (clients[i] != sender_socket) {
            send(clients[i], message, strlen(message), 0);
        }
    }
}

int load_configuration(int *port, int *max_clients) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (file == NULL) {
        perror("Could not open config file");
        return -1;
    }

    char line[100];
    while (fgets(line, sizeof(line), file)) {
        if (strncmp(line, "PORT=", 5) == 0) {
            *port = atoi(line + 5);
        } else if (strncmp(line, "MAX_CLIENTS=", 12) == 0) {
            *max_clients = atoi(line + 12);
        }
    }

    fclose(file);
    return 0;
}