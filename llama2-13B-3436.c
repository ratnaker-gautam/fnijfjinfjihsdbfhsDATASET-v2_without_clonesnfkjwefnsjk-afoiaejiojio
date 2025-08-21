//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define IP_ADDRESS "192.168.1.100" // IP address to scan

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[256];

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set the IP address and port range
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // random port
    inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

    // scan for open ports
    for (port = 1; port <= PORT_RANGE; port++) {
        // construct the socket address
        server_addr.sin_port = htons(port);

        // connect to the server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            // if connection fails, print error message
            perror("connection failed");
            continue;
        }

        // send a request to the server
        send(sock, "GET / HTTP/1.1\r\nHost: 192.168.1.100\r\n\r\n", 32, 0);

        // receive the response
        recv(sock, buffer, 256, 0);

        // print the response
        printf("Port %d: %s\n", port, buffer);

        // close the connection
        close(sock);
    }

    // close the socket
    close(sock);

    return 0;
}