//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold client and server information
typedef struct {
    int sock;
    char *name;
} client_info_t;

// Function to create a socket
int create_socket(int domain, int type, int protocol) {
    int sock = socket(domain, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections
void listen_for_connections(int sock) {
    printf("Listening for incoming connections...\n");
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }
        printf("New client connection from IP address %s and port %d\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        // Handle the incoming connection here
    }
}

// Function to handle incoming client connections
void handle_client(int sock) {
    char buffer[256];
    int bytes_read;

    // Read data from the client
    printf("Reading data from client...\n");
    bytes_read = read(sock, buffer, 256);
    if (bytes_read < 0) {
        perror("read failed");
        exit(EXIT_FAILURE);
    }
    printf("Client message: %s\n", buffer);

    // Echo the message back to the client
    printf("Sending echo message to client...\n");
    send(sock, buffer, bytes_read, 0);
}

int main(int argc, char *argv[]) {
    // Create a socket
    int sock = create_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen_for_connections(sock);

    return 0;
}