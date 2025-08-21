//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define RESPONSE_TEMPLATE "HTTP/1.1 %d %s\r\nContent-Type: text/plain\r\nContent-Length: %zu\r\n\r\n%s"
#define MAX_CLIENTS 5

typedef struct {
    int id;
    char message[200];
} Survivor;

Survivor survivors[MAX_CLIENTS];
int survivor_count = 0;

void create_survivor(const char *message) {
    if (survivor_count < MAX_CLIENTS) {
        survivors[survivor_count].id = survivor_count + 1;
        strncpy(survivors[survivor_count].message, message, sizeof(survivors[survivor_count].message) - 1);
        survivors[survivor_count].message[sizeof(survivors[survivor_count].message) - 1] = '\0';  // Null-terminate
        survivor_count++;
    } else {
        printf("Maximum number of survivors reached!\n");
    }
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0'; // Ensure null-termination
    
    printf("Received request:\n%s\n", buffer);

    // Simple route parsing to simulate a "survivor" POST request
    if (strstr(buffer, "POST /survivor") != NULL) {
        char *message_start = strstr(buffer, "message=");
        if (message_start != NULL) {
            message_start += strlen("message=");
            char *message_end = strstr(message_start, " HTTP");
            if (message_end != NULL) {
                *message_end = '\0'; // Null-terminate the message
                create_survivor(message_start);
                const char *success_response = "Survivor added successfully.";
                dprintf(client_socket, RESPONSE_TEMPLATE, 200, "OK", strlen(success_response), success_response);
            } else {
                const char *error_response = "Failed to parse survivor message.";
                dprintf(client_socket, RESPONSE_TEMPLATE, 400, "Bad Request", strlen(error_response), error_response);
            }
        } else {
            const char *error_response = "Missing message parameter.";
            dprintf(client_socket, RESPONSE_TEMPLATE, 400, "Bad Request", strlen(error_response), error_response);
        }
    } else {
        const char *welcome_response = "Welcome to the Survivor Hub. Post your message!";
        dprintf(client_socket, RESPONSE_TEMPLATE, 200, "OK", strlen(welcome_response), welcome_response);
    }

    close(client_socket);
}

void start_server() {
    int server_socket;
    struct sockaddr_in server_address;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("The Survivor Hub is now live on port %d...\n", PORT);

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue accepting new clients
        }
        handle_client(client_socket);
    }

    close(server_socket);
}

int main() {
    start_server();
    return 0;
}