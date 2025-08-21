//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    char *greeting = "Welcome to the Whimsical Chat AI! Type 'exit' to leave.\n";
    send(new_socket, greeting, strlen(greeting), 0);

    while (1) {
        ssize_t read_size = read(new_socket, buffer, BUFFER_SIZE);
        if (read_size <= 0) {
            printf("Client disconnected.\n");
            break;
        }
        buffer[read_size] = '\0';

        if (strcmp(buffer, "exit\n") == 0) {
            printf("Exiting chat...\n");
            break;
        }

        printf("Client: %s", buffer);
        char response[BUFFER_SIZE];

        if (strstr(buffer, "hello")) {
            snprintf(response, sizeof(response), "AI: Hello, dear human! How can I add a sprinkle of magic to your day?\n");
        } else if (strstr(buffer, "help")) {
            snprintf(response, sizeof(response), "AI: Help is on the way! What do you seek? Knowledge, comfort, or perhaps a riddle?\n");
        } else if (strstr(buffer, "love")) {
            snprintf(response, sizeof(response), "AI: Love is but the greatest adventure! What is your heart whispering to you?\n");
        } else if (strstr(buffer, "life")) {
            snprintf(response, sizeof(response), "AI: Life is a kaleidoscope of experiences! Embrace the colors!\n");
        } else {
            snprintf(response, sizeof(response), "AI: An intriguing observation! Tell me more...\n");
        }

        send(new_socket, response, strlen(response), 0);
        memset(buffer, 0, BUFFER_SIZE);
    }

    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is running and waiting for clients...\n");

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
            perror("Accepting connection failed");
            continue;
        }
        handle_client(new_socket);
    }

    close(server_fd);
    return 0;
}