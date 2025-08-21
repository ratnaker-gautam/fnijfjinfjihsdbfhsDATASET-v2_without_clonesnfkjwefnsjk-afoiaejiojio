//GPT-4o-mini DATASET v1.0 Category: System event logger ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUF_SIZE 256

void *handle_client(void *arg);
void log_event(const char *message);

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

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Set up the server address struct
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Event logger server running on port %d...\n", PORT);

    while (1) {
        // Accept a new client
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Create a thread for handling individual client
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_client, (void*)&new_socket) != 0) {
            perror("Failed to create thread");
            close(new_socket);
        } else {
            pthread_detach(thread_id);
        }
    }

    // Clean up
    close(server_fd);
    return 0;
}

void *handle_client(void *arg) {
    int socket = *(int*)arg;
    char buffer[BUF_SIZE];
    int bytes_read;

    while ((bytes_read = read(socket, buffer, BUF_SIZE)) > 0) {
        buffer[bytes_read] = '\0';  // Null-terminate the string
        log_event(buffer);
        printf("Received log: %s", buffer);
    }

    close(socket);
    return NULL;
}

void log_event(const char *message) {
    FILE *log_file;
    time_t now;
    char time_str[20];

    // Open the log file in append mode
    log_file = fopen("event_log.txt", "a");
    if (!log_file) {
        perror("Could not open log file");
        return;
    }

    // Get the current time and format it
    now = time(NULL);
    strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&now));

    // Write the timestamp and message to the log file
    fprintf(log_file, "[%s] %s", time_str, message);
    fclose(log_file);
}