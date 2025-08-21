//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define IP_ADDRESS "192.168.1.100" // IP address to scan

// Structure to hold port and IP address information
typedef struct {
    int port;
    char ip_address[16];
} port_info_t;

// Function to perform the port scan
void scan_ports(port_info_t *ports, int port_count) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    server_addr.sin_port = htons(0); // scan all ports

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Loop through the port range and perform the scan
    for (int i = 0; i < port_count; i++) {
        // Create a client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket creation failed");
            exit(1);
        }

        // Connect the client socket to the server
        if (connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            exit(1);
        }

        // Get the IP address and port number of the client
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len);
        sprintf(ports[i].ip_address, "%s", inet_ntoa(client_addr.sin_addr));
        ports[i].port = ntohs(client_addr.sin_port);

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);
}

int main() {
    port_info_t ports[PORT_RANGE];
    int port_count = PORT_RANGE;

    // Perform the port scan
    scan_ports(ports, port_count);

    // Print the results
    for (int i = 0; i < port_count; i++) {
        printf("%d - %s\n", ports[i].port, ports[i].ip_address);
    }

    return 0;
}