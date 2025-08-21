//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: curious
// Curious Network Ping Test Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    char hostname[256];
    int result = 0;

    // Check if IP address is valid
    if (!inet_pton(AF_INET, ip_address, hostname)) {
        printf("Invalid IP address: %s\n", ip_address);
        return 1;
    }

    // Create a socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        printf("Could not create socket\n");
        return 1;
    }

    // Set up the destination address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    server_addr.sin_addr.s_addr = inet_addr(ip_address);

    // Send a ping request
    if (sendto(sock, "Ping", strlen("Ping"), 0, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Could not send ping request\n");
        return 1;
    }

    // Receive a ping response
    char buffer[256];
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    if (recvfrom(sock, buffer, sizeof(buffer), 0, (struct sockaddr *)&client_addr, &client_len) < 0) {
        printf("Could not receive ping response\n");
        return 1;
    }

    // Check if the response is valid
    if (strcmp(buffer, "Pong") == 0) {
        printf("Ping response received from %s\n", ip_address);
        result = 0;
    } else {
        printf("Invalid ping response received from %s\n", ip_address);
        result = 1;
    }

    // Close the socket
    close(sock);

    return result;
}