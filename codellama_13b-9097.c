//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PING_HOST "www.google.com"
#define PING_PORT 80
#define PING_TTL 64
#define PING_DATA_LEN 32
#define PING_WAIT_TIME 1000

int main() {
    int sock, bytes_sent, bytes_recv, ttl;
    struct sockaddr_in server_addr;
    char send_data[PING_DATA_LEN], recv_data[PING_DATA_LEN];

    // Create a raw socket
    if ((sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("socket");
        exit(1);
    }

    // Set the TTL
    ttl = PING_TTL;
    if (setsockopt(sock, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) < 0) {
        perror("setsockopt");
        exit(1);
    }

    // Set the destination address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PING_PORT);
    server_addr.sin_addr.s_addr = inet_addr(PING_HOST);

    // Send the ping
    if ((bytes_sent = sendto(sock, send_data, PING_DATA_LEN, 0, (struct sockaddr *) &server_addr, sizeof(server_addr))) < 0) {
        perror("sendto");
        exit(1);
    }

    // Receive the response
    if ((bytes_recv = recv(sock, recv_data, PING_DATA_LEN, 0)) < 0) {
        perror("recv");
        exit(1);
    }

    // Print the response
    printf("Received %d bytes: %s\n", bytes_recv, recv_data);

    // Close the socket
    close(sock);

    return 0;
}