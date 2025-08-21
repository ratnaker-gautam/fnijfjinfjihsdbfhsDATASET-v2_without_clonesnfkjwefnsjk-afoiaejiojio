//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client information
struct client_info {
    int sock;
    char name[50];
};

// Function to handle client connections
void handle_client(int sock) {
    char buffer[256];
    int len;

    // Greet the client
    printf("Welcome, %s!\n", buffer);

    // Read the client's message
    len = read(sock, buffer, 256);
    if (len < 0) {
        perror("read");
        exit(1);
    }

    // Process the client's message
    printf("You said: %s\n", buffer);

    // Send a response back to the client
    strcpy(buffer, "Thank you for your message!");
    send(sock, buffer, strlen(buffer), 0);

    // Close the client connection
    close(sock);
}

// Function to handle server listening
void listen_for_clients() {
    int sock;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(struct sockaddr_in);

    // Create a listening socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept an incoming connection
    sock = accept(sock, NULL, NULL);
    if (sock < 0) {
        perror("accept");
        exit(1);
    }

    // Handle the client connection
    handle_client(sock);
}

int main() {
    listen_for_clients();
    return 0;
}