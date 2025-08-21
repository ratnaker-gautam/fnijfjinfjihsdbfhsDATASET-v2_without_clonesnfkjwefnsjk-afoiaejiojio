//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: shocked
// Ping Test Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define PING_HOST "8.8.8.8" // Google DNS
#define PING_PORT 53

int main(int argc, char **argv) {
    // Create a socket for pinging
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set the ping destination address
    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(PING_PORT);
    if (inet_pton(AF_INET, PING_HOST, &dest_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Send the ping request
    char *ping_data = "ping";
    int ping_size = strlen(ping_data);
    int ping_sent = sendto(sock, ping_data, ping_size, 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr));
    if (ping_sent < 0) {
        perror("sendto");
        exit(1);
    }

    // Wait for the ping response
    char buffer[1024];
    socklen_t buffer_len = sizeof(buffer);
    int ping_recv = recvfrom(sock, buffer, buffer_len, 0, (struct sockaddr *)&dest_addr, &buffer_len);
    if (ping_recv < 0) {
        perror("recvfrom");
        exit(1);
    }

    // Print the ping response
    printf("Ping response: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}