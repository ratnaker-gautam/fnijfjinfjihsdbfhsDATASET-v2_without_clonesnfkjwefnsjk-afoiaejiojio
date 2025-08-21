//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_CLIENTS 10

struct client_info {
    int socket;
    struct sockaddr_in address;
};

void print_client_info(struct client_info* clients, int num_clients) {
    for (int i = 0; i < num_clients; i++) {
        struct client_info* client = &clients[i];
        printf("Client %d: %s:%d\n", i, inet_ntoa(client->address.sin_addr), ntohs(client->address.sin_port));
    }
}

int main(int argc, char* argv[]) {
    // Create a socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket() failed");
        return 1;
    }

    // Set up the server address and bind the socket
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);
    if (bind(server_socket, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        perror("bind() failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen() failed");
        return 1;
    }

    // Accept incoming connections
    struct sockaddr_in client_address;
    socklen_t client_address_len = sizeof(client_address);
    int client_socket = accept(server_socket, (struct sockaddr*)&client_address, &client_address_len);
    if (client_socket < 0) {
        perror("accept() failed");
        return 1;
    }

    // Get the client's IP address and port number
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_address.sin_addr, client_ip, INET_ADDRSTRLEN);
    int client_port = ntohs(client_address.sin_port);

    // Print the client's IP address and port number
    printf("Client connected from %s:%d\n", client_ip, client_port);

    // Close the socket
    close(client_socket);

    return 0;
}