//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/select.h>
#include <sys/time.h>

#define PORT 8080
#define MAX_CONNECTIONS 5
#define MAX_BUFFER 1024

int main(int argc, char **argv) {
    int sock, client, client_len;
    struct sockaddr_in server, client_addr;
    char buffer[MAX_BUFFER];
    int bytes_read;
    struct timeval tv;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Set server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind() failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("listen() failed");
        exit(1);
    }

    while (1) {
        client_len = sizeof(client_addr);
        client = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client < 0) {
            perror("accept() failed");
            exit(1);
        }

        // Set timeout
        tv.tv_sec = 30;
        tv.tv_usec = 0;
        setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

        // Read from client
        bytes_read = read(client, buffer, MAX_BUFFER);
        if (bytes_read < 0) {
            perror("read() failed");
            exit(1);
        }

        // Print received message
        printf("Received message from client: %s\n", buffer);

        // Send response to client
        send(client, "Hello, client!", 13, 0);

        // Close client connection
        close(client);
    }

    close(sock);
    return 0;
}