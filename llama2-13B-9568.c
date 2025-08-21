//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOSTNAME_LENGTH 100

struct host_info {
    int port;
    char hostname[MAX_HOSTNAME_LENGTH];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Scanning for hosts...\n");

    // Scan for hosts in the range of 1024 to 65535
    for (int port = PORT_RANGE; port >= 1024; port--) {
        struct host_info host;
        host.port = port;
        char address[INET_ADDRSTRLEN];
        inet_pton(AF_INET, "0.0.0.0", &host.hostname);

        // Connect to the host and send a request
        if (connect(sock, (struct sockaddr *)&host, sizeof(host)) < 0) {
            perror("connect failed");
            continue;
        }

        // Send a request to the host
        char request[] = "GET / HTTP/1.1\r\n";
        send(sock, request, strlen(request), 0);

        // Receive the response
        char buffer[1024];
        recv(sock, buffer, 1024, 0);

        // Print the response
        printf("Received response from %s:%d: %s\n", host.hostname, host.port, buffer);

        // Close the connection
        close(sock);
    }

    return 0;
}