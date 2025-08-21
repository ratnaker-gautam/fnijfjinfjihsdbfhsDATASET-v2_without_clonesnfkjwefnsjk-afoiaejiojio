//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to translate a single character to alien language
char translate_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return 'X' + ('Z' - ch);
    } else if (ch >= 'a' && ch <= 'z') {
        return 'x' + ('z' - ch);
    }
    return ch; // Return as is if not a letter
}

// Function to translate entire string
void translate(char *input, char *output) {
    while (*input) {
        *output++ = translate_char(*input++);
    }
    *output = '\0';
}

// Server function that listens for translation requests
void run_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char translated[BUFFER_SIZE];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Configure server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);

    // Accept incoming connections
    while ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) >= 0) {
        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received request: %s\n", buffer);
        translate(buffer, translated);
        printf("Translated: %s\n", translated);
        send(new_socket, translated, strlen(translated), 0);
        close(new_socket);
    }

    close(server_fd);
}

// Client function that handles user input
void run_client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char message[BUFFER_SIZE];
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

    while (1) {
        printf("Enter a sentence to translate (or 'exit' to quit): ");
        fgets(message, BUFFER_SIZE, stdin);
        message[strcspn(message, "\n")] = 0; // Remove newline character

        if (strcmp(message, "exit") == 0) {
            break; // Exit loop on "exit"
        }

        send(sock, message, strlen(message), 0);
        read(sock, buffer, BUFFER_SIZE);
        printf("Alien Translation: %s\n", buffer);
    }

    close(sock);
}

int main(int argc, char const *argv[]) {
    if (fork() == 0) {
        // Child process runs the server
        run_server();
    } else {
        // Parent process runs the client
        sleep(1); // Ensure server starts first
        run_client();
    }

    return 0;
}