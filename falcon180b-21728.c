//Falcon-180B DATASET v1.0 Category: Firewall ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define PORT 1234
#define IP "127.0.0.1"
#define ALLOWED_IPS "127.0.0.1"
#define DENIED_IPS "192.168.1.2"

int main() {
    int sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    int addr_size;
    int allowed = 0;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP);
    server_addr.sin_port = htons(PORT);

    // Bind socket to server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        // Accept incoming connection
        addr_size = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &addr_size);
        if (client_sock == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        // Get client IP address
        char client_ip[16];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

        // Check if client IP is allowed or denied
        if (strcmp(ALLOWED_IPS, client_ip) == 0) {
            allowed = 1;
        } else if (strcmp(DENIED_IPS, client_ip) == 0) {
            allowed = 0;
        }

        // Send response to client
        if (allowed) {
            sprintf(buffer, "Connection allowed from %s\n", client_ip);
        } else {
            sprintf(buffer, "Connection denied from %s\n", client_ip);
        }
        send(client_sock, buffer, strlen(buffer), 0);
        close(client_sock);
    }

    close(sock);
    return 0;
}