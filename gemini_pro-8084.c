//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>
#include <pthread.h>

#define PORT 8080

void handle_connection(int socket_fd) {
    char buffer[1024];
    while (1) {
        int bytes_received = recv(socket_fd, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            perror("Recv failed");
            break;
        }
        printf("Received: %s\n", buffer);
        send(socket_fd, buffer, bytes_received, 0);
    }
    close(socket_fd);
}

void start_thread(int socket_fd) {
    pthread_t thread;
    pthread_create(&thread, NULL, (void *)handle_connection, (void *)socket_fd);
    pthread_detach(thread);
}

int main(int argc, char **argv) {
    int server_fd, new_socket_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        client_addr_len = sizeof(client_addr);
        new_socket_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (new_socket_fd < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        start_thread(new_socket_fd);
    }

    close(server_fd);
    return 0;
}