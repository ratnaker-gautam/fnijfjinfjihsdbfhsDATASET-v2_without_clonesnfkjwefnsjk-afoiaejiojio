//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 64

int main(void) {
    int sock, port, i, j;
    struct sockaddr_in server_addr;
    char host_name[MAX_HOST_LEN];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any available port
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr); // IPv4 loopback

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Scan for open ports on a range of hosts
    for (i = 0; i < PORT_RANGE; i++) {
        for (j = 0; j < MAX_HOST_LEN; j++) {
            // Create a host name from the current port and a random number
            sprintf(host_name, "%d.%d.%d.%d", i, j, 0, 0);

            // Create a socket for the host and port
            sock = socket(AF_INET, SOCK_STREAM, 0);
            if (sock < 0) {
                perror("socket creation failed");
                continue;
            }

            // Connect to the host and port
            if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
                perror("connect failed");
                close(sock);
                continue;
            }

            // Check if the port is open
            if (send(sock, "Hello, world!", 13, 0) < 0) {
                perror("send failed");
                close(sock);
                continue;
            }

            // Receive a response from the port
            char buffer[1024];
            recv(sock, buffer, 1024, 0);

            // Print the result
            printf("Port %d on host %s is open\n", i, host_name);

            // Close the socket
            close(sock);
        }
    }

    return 0;
}