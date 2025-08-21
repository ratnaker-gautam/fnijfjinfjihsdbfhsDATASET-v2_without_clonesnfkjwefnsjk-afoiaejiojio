//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

struct packet {
    char *data;
    int len;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    struct packet packet;

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind socket to address and port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        int client_sock = accept(sock, NULL, NULL);

        // Read data from client
        char buffer[1024];
        read(client_sock, buffer, 1024);

        // Check if client sent a GET request
        if (strstr(buffer, "GET /")) {
            // Send back a happy response
            char *happy = "Hello, world!";
            send(client_sock, happy, strlen(happy), 0);
            printf("Served %s\n", happy);
        } else {
            // If not a GET request, just close the connection
            close(client_sock);
        }
    }

    return 0;
}