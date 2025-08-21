//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080

// Structure to hold client and server information
typedef struct {
    char *name;
    int sock;
} client_t;

// Function to create a socket
int create_socket(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }
    return sock;
}

// Function to bind a socket to a port
int bind_socket(int sock, struct sockaddr_in serv_addr) {
    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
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
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    int cli_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (cli_sock < 0) {
        perror("accept failed");
        exit(1);
    }
    return cli_sock;
}

// Function to send and receive data between client and server
void send_receive(int sock) {
    char buffer[1024];
    int bytes_sent, bytes_received;

    // Send data from client to server
    printf("Client: Enter message: ");
    fgets(buffer, 1024, stdin);
    bytes_sent = send(sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("send failed");
        exit(1);
    }

    // Receive data from server to client
    bytes_received = recv(sock, buffer, 1024, 0);
    if (bytes_received < 0) {
        perror("receive failed");
        exit(1);
    }
    printf("Server: Received message: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    int sock_client, sock_server;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket for the client
    sock_client = create_socket();
    if (sock_client < 0) {
        exit(1);
    }

    // Set address and port number for the server
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the server socket to the port
    sock_server = bind_socket(sock_client, serv_addr);
    if (sock_server < 0) {
        exit(1);
    }

    // Listen for incoming connections
    sock_server = listen_socket(sock_server);
    if (sock_server < 0) {
        exit(1);
    }

    // Accept an incoming connection
    sock_client = accept_connection(sock_server);
    if (sock_client < 0) {
        exit(1);
    }

    // Send and receive data between client and server
    send_receive(sock_client);

    // Close the sockets
    close(sock_client);
    close(sock_server);

    return 0;
}