//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: realistic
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
    char buffer[1024];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    host_info.port = htons(1234); // choose a random port
    host_info.host[0] = '\0'; // initialize the host string

    // Connect to a random host
    if (connect(sock, (struct sockaddr *)&host_info, sizeof(host_info)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send a magic packet to the connected host
    send(sock, "Hello, my dear friend!", 14, 0);

    // Receive a response from the connected host
    recv(sock, buffer, 1024, 0);

    // Print the response
    printf("Received message from %s: %s\n", host_info.host, buffer);

    // Close the socket
    close(sock);

    // Scan for open ports on the connected host
    for (int i = 1; i <= PORT_RANGE; i++) {
        struct sockaddr_in server;
        server.sin_family = AF_INET;
        server.sin_port = htons(i);
        server.sin_addr.s_addr = inet_addr(host_info.host);

        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            exit(EXIT_FAILURE);
        }

        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
            printf("Port %d is open on %s\n", i, host_info.host);
            close(sock);
        }
    }

    return 0;
}