//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Structure to store the client and server information
struct client_info {
    char name[50];
    int sock;
};

// Function to create a new client socket
int create_client_socket(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    return sock;
}

// Function to send and receive data between client and server
void send_receive(int sock) {
    char buffer[1024];
    int bytes_sent, bytes_received;

    // Send data from client to server
    printf("Client: Enter your message: ");
    fgets(buffer, 1024, stdin);
    bytes_sent = send(sock, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }

    // Receive data from server
    bytes_received = recv(sock, buffer, 1024, 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }

    // Print received message
    printf("Server: %s\n", buffer);
}

int main(int argc, char *argv[]) {
    int server_sock, client_sock;
    struct client_info client_info;

    // Create server socket
    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) {
        perror("socket");
        exit(1);
    }

    // Bind server socket to port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(server_sock, 3);

    // Accept incoming connection
    client_sock = accept(server_sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept");
        exit(1);
    }

    // Store client information
    client_info.name[0] = '\0';
    client_info.sock = client_sock;

    // Send and receive data between client and server
    send_receive(client_sock);

    // Close client and server sockets
    close(client_sock);
    close(server_sock);

    return 0;
}