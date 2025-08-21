//GPT-4o-mini DATASET v1.0 Category: Chat server ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 256
#define PORT 8080

volatile int connected_clients = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *client_handler(void *socket_desc) {
    int sock = *(int *)socket_desc;
    char buffer[BUFFER_SIZE];
    int n;

    while ((n = read(sock, buffer, sizeof(buffer)-1)) > 0) {
        buffer[n] = '\0';
        pthread_mutex_lock(&mutex);
        printf("A whisper from the depths: %s", buffer);
        pthread_mutex_unlock(&mutex);
        write(sock, "Echo: ", 6);
        write(sock, buffer, n);
    }

    close(sock);
    pthread_mutex_lock(&mutex);
    connected_clients--;
    printf("A mystical entity has departed, clients: %d\n", connected_clients);
    pthread_mutex_unlock(&mutex);
    return 0;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1, addrlen = sizeof(address);
    pthread_t tid;

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Enigmatic Chat Server is running on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
            pthread_mutex_lock(&mutex);
            if (connected_clients < MAX_CLIENTS) {
                connected_clients++;
                pthread_mutex_unlock(&mutex);
                printf("A new seeker has entered the realm! Total clients: %d\n", connected_clients);
                if (pthread_create(&tid, NULL, client_handler, (void *)&new_socket) != 0) {
                    perror("Could not create thread");
                    exit(EXIT_FAILURE);
                }
            } else {
                pthread_mutex_unlock(&mutex);
                char *message = "Server is full, your presence is noted...\n";
                write(new_socket, message, strlen(message));
                close(new_socket);
                printf("A wanderer was turned away, unable to join.\n");
            }
        }
    }

    close(server_fd);
    return 0;
}