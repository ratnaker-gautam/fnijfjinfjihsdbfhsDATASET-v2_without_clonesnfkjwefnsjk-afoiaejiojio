//GPT-4o-mini DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 256

typedef struct {
    char id[10];
    char name[50];
    int age;
} User;

User database[] = {
    {"1", "Alice", 25},
    {"2", "Bob", 30},
    {"3", "Charlie", 22},
    {"4", "Diana", 28},
    {"5", "Eve", 35}
};

void *handle_client(void *client_socket) {
    int sock = *(int *)client_socket;
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(sock, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0';
        printf("Received query: %s\n", buffer);

        // Simulate a database query
        char response[BUFFER_SIZE];
        int found = 0;

        for (int i = 0; i < sizeof(database) / sizeof(User); i++) {
            if (strcmp(database[i].id, buffer) == 0) {
                snprintf(response, sizeof(response), "User found: %s, Age: %d\n", database[i].name, database[i].age);
                found = 1;
                break;
            }
        }

        if (!found) {
            snprintf(response, sizeof(response), "User not found\n");
        }

        write(sock, response, strlen(response));
    }

    close(sock);
    return NULL;
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accepting a new client
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("New connection accepted\n");

        pthread_t client_thread;
        pthread_create(&client_thread, NULL, handle_client, (void *)&new_socket);
        pthread_detach(client_thread);  // Allow thread to clean up after itself
    }

    close(server_fd);
    return 0;
}