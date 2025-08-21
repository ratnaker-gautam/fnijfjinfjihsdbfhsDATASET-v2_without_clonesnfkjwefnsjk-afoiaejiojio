//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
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

int main() {
    int sock, client_sock;
    struct host_info host_info;
    char buffer[256];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    host_info.port = 0;
    host_info.host[0] = 0;

    // Start scanning for hosts
    for (int i = 0; i < PORT_RANGE; i++) {
        // Create a client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("Client socket creation failed");
            continue;
        }

        // Connect to the host
        if (connect(client_sock, (struct sockaddr *)&host_info, sizeof(host_info)) < 0) {
            perror("Connect failed");
            close(client_sock);
            continue;
        }

        // Send a request to the host
        send(client_sock, "GET / HTTP/1.1\r\nHost: ", 256, 0);

        // Receive the response
        recv(client_sock, buffer, 256, 0);

        // Print the response
        printf("Received response from %s:%d:\n%s\n", host_info.host, host_info.port, buffer);

        // Close the client socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}