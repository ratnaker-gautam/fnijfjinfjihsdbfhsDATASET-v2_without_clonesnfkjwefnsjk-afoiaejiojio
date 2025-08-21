//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void init_ports(struct port_info *ports, int num_ports) {
    int i;
    for (i = 0; i < num_ports; i++) {
        ports[i].port = i + 1;
        ports[i].host = "localhost";
    }
}

void scan_ports(struct port_info *ports, int num_ports) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int num_connected = 0;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(ports[0].port);
    server_addr.sin_addr.s_addr = inet_addr(ports[0].host);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept incoming connections
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Print the client address and port
    printf("Client connected from %s port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Increment the number of connected clients
    num_connected++;

    // Close the client socket
    close(client_sock);
}

int main() {
    struct port_info ports[PORT_RANGE];
    int num_ports = PORT_RANGE;

    // Initialize the ports
    init_ports(ports, num_ports);

    // Scan the ports
    scan_ports(ports, num_ports);

    return 0;
}