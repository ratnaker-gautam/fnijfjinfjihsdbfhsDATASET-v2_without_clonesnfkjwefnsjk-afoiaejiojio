//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 65535
#define MAX_BUFFER_SIZE 4096

// Function to check if a port is open on a given host
int port_scanner(char *host, int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return -1;
    }

    // Set the server address
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (inet_aton(host, &serv_addr.sin_addr) == 0) {
        fprintf(stderr, "Invalid host address: %s\n", host);
        return -1;
    }

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        return 0;
    }

    // Close the socket
    close(sockfd);

    // If the connection was successful, the port is open
    return 1;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return 1;
    }

    char *host = argv[1];

    for (int port = 0; port < MAX_PORTS; port++) {
        if (port_scanner(host, port)) {
            printf("Port %d is open on %s\n", port, host);
        }
    }

    return 0;
}