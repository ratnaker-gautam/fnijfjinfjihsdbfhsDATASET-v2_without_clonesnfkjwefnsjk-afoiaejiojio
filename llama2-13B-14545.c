//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server_addr;
    char *host_name;
    int host_ip;

    // Initialize the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set the host and port range
    host_name = "www.example.com";
    port = 1024;

    // Create the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(host_name);
    server_addr.sin_port = htons(port);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Get the server's IP address
    host_ip = ntohl(server_addr.sin_addr.s_addr);

    // Print the server's IP address and port
    printf("Server IP: %s\n", inet_ntoa(server_addr.sin_addr));
    printf("Server Port: %d\n", ntohs(server_addr.sin_port));

    // Scan the port range
    for (port = 1; port < PORT_RANGE; port++) {
        // Create a new socket
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket failed");
            exit(EXIT_FAILURE);
        }

        // Set the client address structure
        struct sockaddr_in client_addr;
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = server_addr.sin_addr.s_addr;
        client_addr.sin_port = htons(port);

        // Connect to the server
        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect failed");
            exit(EXIT_FAILURE);
        }

        // Send a request to the server
        char request[] = "GET / HTTP/1.1\r\nHost: www.example.com\r\n\r\n";
        send(client_sock, request, strlen(request), 0);

        // Receive the response from the server
        char response[4096];
        recv(client_sock, response, sizeof(response), 0);

        // Print the response
        printf("Response from port %d: %s\n", port, response);

        // Close the socket
        close(client_sock);
    }

    // Close the server socket
    close(sock);

    return 0;
}