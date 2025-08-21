//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: enthusiastic
/*
 * 😃 Network Ping Test 🤖
 * 
 * This program pings a remote host and prints the time it takes to receive a response.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 65535
#define PING_PORT 80

struct timeval start_time, end_time;
int sock, bytes_sent, bytes_received;
char packet[MAX_PACKET_SIZE];

void send_ping() {
    // Create a socket
    sock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Set up the packet
    memset(packet, 0, MAX_PACKET_SIZE);
    packet[0] = 8;  // ICMP type
    packet[1] = 0;  // ICMP code
    packet[2] = 0;  // checksum
    packet[3] = 0;  // checksum
    packet[4] = 0;  // identifier
    packet[5] = 0;  // sequence number

    // Send the packet
    bytes_sent = send(sock, packet, MAX_PACKET_SIZE, 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }

    // Wait for the response
    bytes_received = recv(sock, packet, MAX_PACKET_SIZE, 0);
    if (bytes_received < 0) {
        perror("recv");
        exit(1);
    }

    // Calculate the time it took to receive the response
    gettimeofday(&end_time, NULL);
    long long response_time = (end_time.tv_sec - start_time.tv_sec) * 1000 + (end_time.tv_usec - start_time.tv_usec) / 1000;

    // Print the response time
    printf("Response time: %lld ms\n", response_time);

    // Close the socket
    close(sock);
}

int main(int argc, char *argv[]) {
    // Get the remote host's address
    struct sockaddr_in remote_addr;
    memset(&remote_addr, 0, sizeof(remote_addr));
    remote_addr.sin_family = AF_INET;
    remote_addr.sin_port = htons(PING_PORT);
    if (inet_pton(AF_INET, argv[1], &remote_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(1);
    }

    // Get the start time
    gettimeofday(&start_time, NULL);

    // Send the ping
    send_ping();

    return 0;
}