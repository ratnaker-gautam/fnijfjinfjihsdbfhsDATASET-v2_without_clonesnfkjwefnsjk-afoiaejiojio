//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

int main(void) {
    int sock, port, i, j, host_len;
    struct sockaddr_in server_addr;
    char *host_name;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(0);

    // Bind the socket to a wildcard address and listen for incoming connections
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Port scanner listening on port range %d-%d...\n", PORT_RANGE, PORT_RANGE);

    // Loop through the port range and scan for open ports
    for (port = PORT_RANGE; port <= PORT_RANGE; port++) {
        // Create a socket for each port to be scanned
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            exit(EXIT_FAILURE);
        }

        // Set up the server address structure for the current port
        server_addr.sin_port = htons(port);
        if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("binding failed");
            exit(EXIT_FAILURE);
        }

        // Listen for incoming connections on the current port
        if (listen(sock, 1) < 0) {
            perror("listening failed");
            exit(EXIT_FAILURE);
        }

        // Scan the hostname and IP address of the connected client
        host_len = sizeof(server_addr.sin_addr);
        if (getpeername(sock, (struct sockaddr *)&server_addr, &host_len) < 0) {
            perror("getpeername failed");
            exit(EXIT_FAILURE);
        }

        // Print the hostname and IP address of the connected client
        host_name = inet_ntoa(server_addr.sin_addr);
        printf("Port %d is open on host %s\n", port, host_name);

        // Close the socket and move on to the next port
        close(sock);
    }

    // Close the listening socket
    close(sock);

    return 0;
}