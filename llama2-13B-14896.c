//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    char hostname[100];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the address of the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(0);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Loop through the port range and perform the scan
    for (port = 1; port <= PORT_RANGE; port++) {
        // Create a string to store the hostname and port
        sprintf(hostname, "localhost:%d", port);

        // Connect to the server using the hostname and port
        if ((connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr))) < 0) {
            perror("Connection failed");
            continue;
        }

        // Send a request to the server
        char request[] = "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n";
        send(sock, request, strlen(request), 0);

        // Receive the response from the server
        char response[1024];
        recv(sock, response, 1024, 0);

        // Print the response from the server
        printf("Response from %s:%d: %s\n", hostname, port, response);

        // Close the connection
        close(sock);
    }

    return 0;
}