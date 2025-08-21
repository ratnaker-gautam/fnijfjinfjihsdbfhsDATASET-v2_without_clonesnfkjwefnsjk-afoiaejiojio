//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *hostname;
};

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    fd_set read_fds, write_fds;
    struct port_info *ports;
    int port_count = 0;

    if (argc < 2) {
        printf("Usage: %s <target_ip_address>\n", argv[0]);
        return 1;
    }

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // Resolve the target IP address
    if (getaddrinfo(argv[1], NULL, &server_addr) != 0) {
        perror("getaddrinfo() failed");
        return 1;
    }

    // Create a list of target ports
    ports = malloc(sizeof(struct port_info) * PORT_RANGE);
    for (int i = 0; i < PORT_RANGE; i++) {
        ports[i].port = htons(i + 1);
        ports[i].hostname = argv[1];
        port_count++;
    }

    // Set up the select() function
    FD_ZERO(&read_fds);
    FD_ZERO(&write_fds);
    FD_SET(sock, &read_fds);
    FD_SET(sock, &write_fds);

    // Loop through the target ports and listen for incoming connections
    for (int i = 0; i < port_count; i++) {
        struct port_info *port = &ports[i];

        // Set up the server address for the current port
        memcpy(&server_addr, &ports[i].port, sizeof(server_addr));

        // Listen for incoming connections on the current port
        if (listen(sock, 3) < 0) {
            perror("listen() failed");
            return 1;
        }

        // Accept incoming connections
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept() failed");
            return 1;
        }

        // Add the client socket to the read and write sets
        FD_SET(client_sock, &read_fds);
        FD_SET(client_sock, &write_fds);

        // Read data from the client socket
        read_data(client_sock, port->hostname);
    }

    // Wait for incoming connections on any of the target ports
    select(sock + 1, &read_fds, &write_fds, NULL, NULL);

    // Close the socket and free the memory
    close(sock);
    free(ports);

    return 0;
}

// Read data from the client socket
void read_data(int sock, char *hostname) {
    char buffer[1024];
    int bytes_read = read(sock, buffer, 1024);
    if (bytes_read < 0) {
        perror("read() failed");
        return;
    }

    // Print the received data and the client IP address
    printf("Received data from %s:%d:\n%s\n", hostname, sock, buffer);
}