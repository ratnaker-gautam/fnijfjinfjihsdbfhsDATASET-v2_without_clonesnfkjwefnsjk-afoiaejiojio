//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to hold the client and server information
struct client_info {
    int sock;
    char *name;
};

// Function to create a socket
int create_socket(int af, int type, int protocol) {
    int sock = socket(af, type, protocol);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to bind the socket to a specific address and port
int bind_socket(int sock, struct sockaddr *addr, socklen_t addrlen) {
    if (bind(sock, addr, addrlen) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to listen for incoming connections
int listen_socket(int sock) {
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }
    return sock;
}

// Function to accept an incoming connection
int accept_connection(int listen_sock) {
    int client_sock = accept(listen_sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }
    return client_sock;
}

// Function to send and receive data between the client and server
int send_receive(int sock, char *message) {
    send(sock, message, strlen(message), 0);
    char buff[1024];
    recv(sock, buff, 1024, 0);
    printf("%s\n", buff);
    return 0;
}

// Function to handle the client-server communication
void handle_client(int sock) {
    char name[50];
    printf("Client connected...\n");
    send_receive(sock, "What is your name?");
    recv(sock, name, 50, 0);
    printf("Hello, %s!\n", name);
    send_receive(sock, "Welcome to the server!");
}

int main(int argc, char *argv[]) {
    // Create the server socket
    int server_sock = create_socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (server_sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Bind the server socket to a specific address and port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    bind_socket(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen_socket(server_sock);

    // Accept an incoming connection
    int client_sock = accept_connection(server_sock);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Handle the client-server communication
    handle_client(client_sock);

    // Close the server and client sockets
    close(server_sock);
    close(client_sock);

    return 0;
}