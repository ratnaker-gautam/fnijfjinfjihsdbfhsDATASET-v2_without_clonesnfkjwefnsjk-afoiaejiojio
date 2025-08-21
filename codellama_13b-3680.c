//Code Llama-13B DATASET v1.0 Category: Browser Plugin ; Style: modular
// browser_plugin.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

// Function prototypes
int create_server_socket();
void signal_handler(int sig);
void send_message(int client_sock, char *message);
void recv_message(int client_sock, char *message);

// Global variables
int server_sock;

int main(int argc, char *argv[]) {
    // Create a server socket
    server_sock = create_server_socket();

    // Create a signal handler for SIGINT
    signal(SIGINT, signal_handler);

    // Main loop
    while (1) {
        // Accept a new client connection
        int client_sock = accept(server_sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept");
            exit(1);
        }

        // Receive a message from the client
        char message[1024];
        recv_message(client_sock, message);

        // Print the received message
        printf("Received message: %s\n", message);

        // Send a message back to the client
        send_message(client_sock, "Hello, client!");

        // Close the client connection
        close(client_sock);
    }

    return 0;
}

// Function definitions

int create_server_socket() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to a port and address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(1);
    }

    return sock;
}

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("Received SIGINT signal, closing server...\n");
        close(server_sock);
        exit(0);
    }
}

void send_message(int client_sock, char *message) {
    send(client_sock, message, strlen(message), 0);
}

void recv_message(int client_sock, char *message) {
    int bytes_recvd = recv(client_sock, message, 1024, 0);
    if (bytes_recvd < 0) {
        perror("recv");
        exit(1);
    }
}