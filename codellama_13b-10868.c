//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: shape shifting
/*
 * Network Ping Test in a Shape Shifting Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    // Get the hostname from the arguments
    char *hostname = argv[1];

    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Set up the socket address structure
    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    if (inet_pton(AF_INET, hostname, &server.sin_addr) == 0) {
        printf("Error converting IP address\n");
        return 1;
    }

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    // Send a ping request to the server
    char *ping_request = "GET / HTTP/1.1\r\nHost: %s\r\n\r\n";
    char request[1024];
    sprintf(request, ping_request, hostname);
    if (send(sock, request, strlen(request), 0) == -1) {
        printf("Error sending ping request\n");
        return 1;
    }

    // Receive the server's response
    char response[1024];
    if (recv(sock, response, sizeof(response), 0) == -1) {
        printf("Error receiving response\n");
        return 1;
    }

    // Check the response for the expected pattern
    char *pattern = "HTTP/1.1 200 OK";
    if (strstr(response, pattern) == NULL) {
        printf("Error: Unexpected response\n");
        return 1;
    }

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sock);

    return 0;
}