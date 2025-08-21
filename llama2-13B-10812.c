//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define MAX_CONN 1024
#define PORT 8080

struct sockaddr_in server_addr;
struct sockaddr_in client_addr;
int sock_server, sock_client;

void init_server() {
    // Create a socket
    sock_server = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_server < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sock_server, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock_server, MAX_CONN) < 0) {
        perror("listen failed");
        exit(1);
    }
}

void handle_client(int sock) {
    // Accept the incoming connection
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    if (accept(sock, (struct sockaddr *)&client_addr, &client_len) < 0) {
        perror("accept failed");
        exit(1);
    }

    // Print the client address and port
    printf("Client address: %s, port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Close the connection
    close(sock);
}

int main() {
    init_server();

    while (1) {
        // Wait for an incoming connection
        int sock = accept(sock_server, NULL, NULL);
        handle_client(sock);
    }

    return 0;
}