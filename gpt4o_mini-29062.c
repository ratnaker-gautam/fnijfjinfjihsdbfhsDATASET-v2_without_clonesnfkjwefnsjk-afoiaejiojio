//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 5

void *client_handler(void *arg);
void log_message(const char *message);
void paranoid_check(int condition, const char *message);
void sanitize_input(char *input);

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    
    paranoid_check((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0, "Socket creation failed!");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    paranoid_check(bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0, "Binding failed!");

    paranoid_check(listen(server_fd, MAX_CONNECTIONS) < 0, "Listening failed!");

    log_message("Server is running... Waiting for connections...");

    while (true) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            log_message("Error accepting connection.");
            continue;
        }
        
        log_message("New connection established.");
        
        pthread_t thread_id;
        paranoid_check(pthread_create(&thread_id, NULL, client_handler, (void*)&new_socket) != 0, "Failed to create thread.");
    }

    close(server_fd);
    return 0;
}

void *client_handler(void *arg) {
    int sock = *(int*)arg;
    char buffer[BUFFER_SIZE] = {0};
    int read_size;

    while ((read_size = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        log_message("Received data.");
        sanitize_input(buffer);
        send(sock, buffer, strlen(buffer), 0);
        log_message("Sent data back to client.");
    }

    if (read_size == 0) {
        log_message("Client disconnected.");
        fflush(stdout);
    } else {
        log_message("recv failed.");
    }

    close(sock);
    pthread_exit(NULL);
}

void log_message(const char *message) {
    FILE *log_file = fopen("server.log", "a");
    if (log_file) {
        fprintf(log_file, "%s\n", message);
        fclose(log_file);
    } else {
        perror("Failed to open log file");
    }
}

void paranoid_check(int condition, const char *message) {
    if (condition) {
        perror(message);
        exit(EXIT_FAILURE);
    }
}

void sanitize_input(char *input) {
    // Basic input sanitization
    char *pos;
    if ((pos = strchr(input, '\n')) != NULL) {
        *pos = '\0';  // Remove trailing newline
    }
    for (int i = 0; input[i]; i++) {
        if (!isalnum(input[i]) && input[i] != ' ') {
            input[i] = '_';  // Replace unwanted characters
        }
    }
}