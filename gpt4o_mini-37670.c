//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

void *client_handler(void *client_socket);
void broadcast_message(const char *message, int current_client);
void error(const char *msg);

int client_sockets[MAX_CLIENTS];
int client_count = 0;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating the server socket using the heart and soul of TCP/IP
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("socket failed");

    // Set socket options to allow reuse
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
        error("setsockopt failed");

    // Bind the socket to the port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
        error("bind failed");

    // Enable a maximum of 5 clients to listen in
    if (listen(server_fd, 5) < 0)
        error("listen failed");
    
    printf("🛡️ Chat server started on port %d... \n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0)
            error("accept failed");
        
        // Add new client to the clients list
        if (client_count < MAX_CLIENTS) {
            client_sockets[client_count] = new_socket;
            pthread_t thread_id;
            pthread_create(&thread_id, NULL, client_handler, (void*)&new_socket);
            client_count++;
        } else {
            const char *msg = "Chat room is full! Please try again later.\n";
            send(new_socket, msg, strlen(msg), 0);
            close(new_socket);
        }
    }

    return 0;
}

void *client_handler(void *client_socket) {
    int sock = *(int*)client_socket;
    char buffer[BUFFER_SIZE];
    char name[BUFFER_SIZE];
    
    // Get the client's name
    recv(sock, name, BUFFER_SIZE, 0);
    // Inform all clients of the new arrival
    char welcome_msg[BUFFER_SIZE];
    snprintf(welcome_msg, sizeof(welcome_msg), "%s has joined the chat!\n", name);
    printf("%s", welcome_msg);
    broadcast_message(welcome_msg, sock);
    
    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
        
        if (bytes_received <= 0) {
            // Client disconnected
            printf("%s has left the chat.\n", name);
            char goodbye_msg[BUFFER_SIZE];
            snprintf(goodbye_msg, sizeof(goodbye_msg), "%s has left the chat.\n", name);
            broadcast_message(goodbye_msg, sock);
            break;
        } else {
            // Broadcast the received message
            char msg_to_broadcast[BUFFER_SIZE + BUFFER_SIZE];
            snprintf(msg_to_broadcast, sizeof(msg_to_broadcast), "%s: %s", name, buffer);
            printf("%s", msg_to_broadcast);
            broadcast_message(msg_to_broadcast, sock);
        }
    }

    close(sock);
    return NULL;
}

void broadcast_message(const char *message, int current_client) {
    for (int i = 0; i < client_count; i++) {
        if (client_sockets[i] != current_client) {
            send(client_sockets[i], message, strlen(message), 0);
        }
    }
}

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}