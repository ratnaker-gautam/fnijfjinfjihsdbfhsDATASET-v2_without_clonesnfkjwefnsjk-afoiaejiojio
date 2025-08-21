//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

struct host_info {
    int port;
    char host[MAX_HOST_LEN];
};

void scan_ports(int start, int end) {
    int sock, client_sock;
    struct host_info host_info;
    socklen_t len = sizeof(host_info);
    char buffer[INET_ADDRSTRLEN];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    memset(&host_info, 0, sizeof(host_info));
    host_info.port = start;
    host_info.host[0] = '\0';

    // Scan for open ports
    for (int i = start; i <= end; i++) {
        // Create a client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("client socket creation failed");
            continue;
        }

        // Connect to the target host and port
        if (connect(client_sock, (struct sockaddr *)&host_info, len) < 0) {
            perror("connect failed");
            close(client_sock);
            continue;
        }

        // Send a request to the server
        send(client_sock, "HELLO", 5, 0);

        // Receive the response from the server
        recv(client_sock, buffer, INET_ADDRSTRLEN, 0);

        // Print the response
        printf("%s\n", buffer);

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);
}

int main() {
    int start_port = 1024;
    int end_port = 65535;

    scan_ports(start_port, end_port);

    return 0;
}