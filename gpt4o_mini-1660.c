//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 256

static int client_sockets[MAX_CLIENTS] = {0};
static char *client_names[MAX_CLIENTS] = { NULL };

void *handle_client(void *arg);
void send_message(const char *message, int sender_index);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🎉 Chat Server is Live on PORT %d! 🎉\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        printf("🆕 New user connected, socket fd: %d\n", new_socket);

        // Find an empty spot for the new client
        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_sockets[i] == 0) {
                client_sockets[i] = new_socket;
                pthread_t thread_id;
                if (pthread_create(&thread_id, NULL, handle_client, (void *)(intptr_t)i) != 0) {
                    perror("Thread creation failed");
                }
                break;
            }
        }
    }
    return 0;
}

// Function to handle client communication
void *handle_client(void *arg) {
    int index = (intptr_t)arg;
    int sock = client_sockets[index];
    char buffer[BUFFER_SIZE] = {0};
    char *name = malloc(30);
    sprintf(name, "User%d", index + 1);
    client_names[index] = name;

    // Announce new user
    send_message("has joined the chat!", index);

    while (1) {
        int bytes_read = read(sock, buffer, sizeof(buffer) - 1);
        if (bytes_read <= 0) {
            printf("🚪 User disconnected: %s\n", name);
            close(sock);
            client_sockets[index] = 0;
            send_message("has left the chat!", index);
            free(client_names[index]);
            break;
        }

        buffer[bytes_read] = '\0';
        printf("📩 [%s]: %s", name, buffer);
        send_message(buffer, index);
    }

    return NULL;
}

// Function to send messages to all clients except the sender
void send_message(const char *message, int sender_index) {
    for (int i = 0; i < MAX_CLIENTS; i++) {
        if (client_sockets[i] != 0 && i != sender_index) {
            char msg[BUFFER_SIZE + 30];
            sprintf(msg, "%s: %s", client_names[sender_index], message);
            if (write(client_sockets[i], msg, strlen(msg)) < 0) {
                perror("Message send failed");
            }
        }
    }
}