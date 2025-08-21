//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: real-life
// Ping Test Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PING_DATA_SIZE 32
#define PING_TIMEOUT 2

int main(int argc, char *argv[]) {
    // Check if the number of arguments is correct
    if (argc != 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    // Create a socket for the ping test
    int sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        return 1;
    }

    // Set the destination address
    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = 0;
    if (inet_pton(AF_INET, argv[1], &dest_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    // Set the timeout
    struct timeval timeout;
    timeout.tv_sec = PING_TIMEOUT;
    timeout.tv_usec = 0;
    if (setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        perror("setsockopt");
        return 1;
    }

    // Send the ping request
    char ping_data[PING_DATA_SIZE];
    memset(ping_data, 0, PING_DATA_SIZE);
    if (sendto(sock, ping_data, PING_DATA_SIZE, 0, (struct sockaddr *)&dest_addr, sizeof(dest_addr)) < 0) {
        perror("sendto");
        return 1;
    }

    // Receive the ping response
    char resp_data[PING_DATA_SIZE];
    struct sockaddr_in resp_addr;
    socklen_t resp_addr_len = sizeof(resp_addr);
    if (recvfrom(sock, resp_data, PING_DATA_SIZE, 0, (struct sockaddr *)&resp_addr, &resp_addr_len) < 0) {
        perror("recvfrom");
        return 1;
    }

    // Print the ping response
    printf("Ping response from %s: bytes=%d time=%.3f ms\n",
        inet_ntoa(resp_addr.sin_addr),
        resp_addr.sin_family,
        (float)resp_addr.sin_port);

    // Close the socket
    close(sock);

    return 0;
}