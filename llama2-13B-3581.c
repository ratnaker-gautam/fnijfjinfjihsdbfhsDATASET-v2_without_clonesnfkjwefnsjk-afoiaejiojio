//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

void print_port_list(int sock) {
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    int client_sock;

    // Initialize the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(0);

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket creation failed");
        return;
    }

    // Set up the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sock);
        return;
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        close(sock);
        return;
    }

    // Accept an incoming connection
    if ((client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len)) < 0) {
        perror("accept failed");
        close(sock);
        return;
    }

    // Print the client's IP address and port number
    printf("Client connected from IP address %s and port %d\n",
           inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    // Close the client socket
    close(client_sock);
}

int main() {
    int sock = 0;

    // Create a socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket creation failed");
        return 1;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        close(sock);
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, PORT_RANGE) < 0) {
        perror("listen failed");
        close(sock);
        return 1;
    }

    // Start the port scanning loop
    while (1) {
        print_port_list(sock);
    }

    return 0;
}