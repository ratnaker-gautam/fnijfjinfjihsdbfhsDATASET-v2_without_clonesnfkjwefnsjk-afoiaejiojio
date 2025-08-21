//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock = 0;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    char *host_name = "localhost";
    int port = 0;

    // Set up the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(host_name);
    server_addr.sin_port = htons(port);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, client_len) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Set up the port range
    int low = 1;
    int high = PORT_RANGE;

    // Scan for open ports
    while (low <= high) {
        port = low;
        if (connect(sock, (struct sockaddr *)&server_addr, client_len) == 0) {
            printf("Port %d is open\n", port);
            high = port - 1;
        } else {
            low++;
        }
    }

    // Close the socket
    close(sock);

    return 0;
}