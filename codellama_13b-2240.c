//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: Sherlock Holmes
// Chat server in a Sherlock Holmes style
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Struct for storing client information
struct client_info {
    int sock;
    struct sockaddr_in addr;
};

// Function to handle incoming connections
void handle_client(struct client_info* client) {
    char buffer[1024];
    int n;

    // Receive message from client
    n = recv(client->sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // Print message to console
    printf("Received message: %s\n", buffer);

    // Send message back to client
    n = send(client->sock, buffer, n, 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // Close socket
    close(client->sock);
}

int main(int argc, char* argv[]) {
    int sock, new_sock;
    struct sockaddr_in addr, client_addr;
    socklen_t client_len;
    struct client_info client;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set address and port
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8000);

    // Bind socket to address
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // Accept incoming connection
    client_len = sizeof(client_addr);
    new_sock = accept(sock, (struct sockaddr*)&client_addr, &client_len);
    if (new_sock < 0) {
        perror("accept");
        exit(1);
    }

    // Create client information struct
    client.sock = new_sock;
    client.addr = client_addr;

    // Handle incoming connection
    handle_client(&client);

    return 0;
}