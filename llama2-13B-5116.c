//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CLIENT_CONNS 5
#define MAX_PACKET_SIZE 1024

// Structure to store client connection information
struct client_info {
    int sock;
    struct sockaddr_in client_addr;
    char client_ip[INET_ADDRSTRLEN];
};

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock;
    sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        return sock;
    }
    return sock;
}

// Function to bind a socket to a specific address and port
int bind_socket(int sock, struct sockaddr_in *addr) {
    if (bind(sock, addr, sizeof(*addr)) < 0) {
        perror("binding failed");
        return sock;
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, MAX_CLIENT_CONNS) < 0) {
        perror("listening failed");
        return sock;
    }
    return sock;
}

// Function to accept an incoming connection
int accept_connection(int listen_sock) {
    int client_sock;
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);

    client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        return client_sock;
    }

    // Print the client IP address and port
    printf("Accepted connection from client IP: %s, port: %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    return client_sock;
}

// Function to handle incoming data from a client
int handle_data(int sock) {
    char buffer[MAX_PACKET_SIZE];
    int bytes_read;

    // Read data from the client
    bytes_read = recv(sock, buffer, MAX_PACKET_SIZE, 0);
    if (bytes_read < 0) {
        perror("receive failed");
        return sock;
    }

    // Print the received data
    printf("Received data from client: %s\n", buffer);

    // Send a response back to the client
    char *message = "Hello, client!";
    send(sock, message, strlen(message), 0);

    return sock;
}

int main() {
    int listen_sock = create_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listen_sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    // Bind the socket to a specific address and port
    struct sockaddr_in listen_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(1234)
    };
    bind_socket(listen_sock, &listen_addr);

    // Listen for incoming connections
    listen_sock = listen_socket(listen_sock);
    if (listen_sock < 0) {
        perror("listening failed");
        return 1;
    }

    // Accept an incoming connection
    int client_sock = accept_connection(listen_sock);
    if (client_sock < 0) {
        perror("accept failed");
        return 1;
    }

    // Handle incoming data from the client
    handle_data(client_sock);

    return 0;
}