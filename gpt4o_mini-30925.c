//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 5
#define BUFFER_SIZE 1024

void* handle_client(void* args);
void fetch_emails(int client_socket);
void send_email(int client_socket, const char* email);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    pthread_t thread_id;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket to port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Email client server running on port %d\n", PORT);

    while (1) {
        // Accept client connections
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &client_addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected\n");

        // Create a new thread for the client
        if (pthread_create(&thread_id, NULL, handle_client, (void*)&client_socket) != 0) {
            perror("Thread creation failed");
        }

        // Detach the thread to clean resources automatically when it finishes
        pthread_detach(thread_id);
    }

    // Close the server socket
    close(server_socket);
    return 0;
}

void* handle_client(void* args) {
    int client_socket = *(int*)args;
    char buffer[BUFFER_SIZE];
    int n;

    while (1) {
        // Clear buffer and receive message
        memset(buffer, 0, BUFFER_SIZE);
        n = recv(client_socket, buffer, BUFFER_SIZE, 0);
        if (n <= 0) {
            printf("Client disconnected\n");
            break;
        }

        // Handle command
        if (strncmp(buffer, "FETCH", 5) == 0) {
            fetch_emails(client_socket);
        } else if (strncmp(buffer, "SEND", 4) == 0) {
            send_email(client_socket, buffer + 5);
        } else {
            const char* message = "Invalid command!\n";
            send(client_socket, message, strlen(message), 0);
        }
    }

    close(client_socket);
    return NULL;
}

void fetch_emails(int client_socket) {
    const char* emails[] = {
        "1. Email from Alice: Meeting at 10 AM\n",
        "2. Email from Bob: Project update\n",
        "3. Email from Charlie: Lunch invitation\n"
    };

    for (int i = 0; i < 3; i++) {
        send(client_socket, emails[i], strlen(emails[i]), 0);
    }
}

void send_email(int client_socket, const char* email) {
    // Here we would typically send the email to the server
    printf("Email sent: %s\n", email);

    const char* message = "Email sent successfully!\n";
    send(client_socket, message, strlen(message), 0);
}