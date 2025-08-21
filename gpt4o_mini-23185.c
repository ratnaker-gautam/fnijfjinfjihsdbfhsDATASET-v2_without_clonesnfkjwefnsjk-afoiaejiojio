//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: happy
// HappyQuotesServer.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

const char* happy_quotes[] = {
    "Keep your face always toward the sunshine—and shadows will fall behind you.",
    "The happiest way to live life is to be grateful for every moment.",
    "The purpose of our lives is to be happy.",
    "Happiness is not something ready made. It comes from your own actions.",
    "The best way to cheer yourself is to try to cheer someone else up."
};

void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("🎉 Happy Quotes Server is running on port %d 🎉\n", PORT);
    
    while (1) {
        printf("😄 Waiting for connections...\n");
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, \
            (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[BUFFER_SIZE] = {0};
        read(new_socket, buffer, BUFFER_SIZE);
        printf("📨 Request received: %s\n", buffer);

        // Sending back a happy quote
        const char* quote = happy_quotes[rand() % (sizeof(happy_quotes)/sizeof(happy_quotes[0]))];
        send(new_socket, quote, strlen(quote), 0);
        printf("📬 Sending back quote: %s\n", quote);
        
        close(new_socket);
    }
}

// HappyQuotesClient.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void start_client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "Send me a happy quote!";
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

    // Attempt to connect to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed \n");
        return;
    }

    send(sock, message, strlen(message), 0);
    printf("✉️  Message sent to server: %s\n", message);
    read(sock, buffer, BUFFER_SIZE);
    printf("💬 Received from server: %s\n", buffer);
    
    close(sock);
}

int main() {
    srand(time(NULL)); // Seed for random quotes
    if (fork() == 0) {
        start_server(); // Start server in child process
    } else {
        sleep(1); // Let the server start
        start_client(); // Start client in parent process
    }
    return 0;
}