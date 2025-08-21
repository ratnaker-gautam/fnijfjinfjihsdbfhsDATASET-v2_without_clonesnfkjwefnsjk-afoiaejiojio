//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: detailed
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

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock;
    sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(1);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }
    return sock;
}

// Function to accept an incoming connection
int accept_connection(int sock) {
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }
    return client_sock;
}

// Function to handle client requests
void handle_client(int sock) {
    char buffer[256];
    int bytes_read;

    // Read request from client
    printf("Client: %s\n", buffer);
    bytes_read = read(sock, buffer, 256);
    if (bytes_read < 0) {
        perror("read failed");
        exit(1);
    }

    // Process request
    if (strcmp(buffer, "GIVE_ME_A_PIZZA") == 0) {
        printf("Server: Sure thing! You got a pizza.\n");
    } else if (strcmp(buffer, "TALK_TO_ME") == 0) {
        printf("Server: Hey there! What's up?\n");
    } else {
        printf("Server: Unknown request. Try again?\n");
    }

    // Send response to client
    bytes_read = write(sock, "Hello from the server!", 256);
    if (bytes_read < 0) {
        perror("write failed");
        exit(1);
    }
}

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct client_info client_info;

    // Create a socket
    sock = create_socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        exit(1);
    }

    // Bind the socket to a port
    client_sock = bind_socket(sock, PORT);
    if (client_sock < 0) {
        exit(1);
    }

    // Listen for incoming connections
    listen_socket(client_sock);

    while (1) {
        // Accept an incoming connection
        client_sock = accept_connection(client_sock);
        if (client_sock < 0) {
            exit(1);
        }

        // Handle the client request
        handle_client(client_sock);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}