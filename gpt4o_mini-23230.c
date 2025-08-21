//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to get the current time as a string
const char* get_current_time() {
    time_t now = time(NULL);
    return ctime(&now);
}

// Server side
void server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received message: %s\n", buffer);
        
        // Respond based on the received message
        if (strcmp(buffer, "Hello") == 0) {
            char *response = "Hello, client!";
            send(new_socket, response, strlen(response), 0);
        } else if (strcmp(buffer, "What time is it?") == 0) {
            const char *time_response = get_current_time();
            send(new_socket, time_response, strlen(time_response), 0);
        } else {
            char *default_response = "I don't understand.";
            send(new_socket, default_response, strlen(default_response), 0);
        }

        close(new_socket);
        memset(buffer, 0, BUFFER_SIZE);  // Clear buffer for next message
    }

    close(server_fd);
}

// Client side
void client(const char *message) {
    struct sockaddr_in serv_addr;
    int sock = 0;
    char buffer[BUFFER_SIZE] = {0};

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/ Address not supported \n");
        return;
    }

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    send(sock, message, strlen(message), 0);
    printf("Message sent: %s\n", message);
    read(sock, buffer, BUFFER_SIZE);
    printf("Server response: %s\n", buffer);
    close(sock);
}

int main() {
    // Start the server in a separate forked process
    if (fork() == 0) {
        server();
    }

    sleep(1);  // Allow server to start

    // Send client messages
    client("Hello");
    sleep(1);
    client("What time is it?");
    sleep(1);
    client("Unknown command");

    return 0;
}