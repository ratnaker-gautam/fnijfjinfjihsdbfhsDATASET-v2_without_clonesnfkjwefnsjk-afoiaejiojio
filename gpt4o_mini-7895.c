//GPT-4o-mini DATASET v1.0 Category: Network Ping Test ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <signal.h>

// Define a structure for testing the ping
typedef struct {
    char ip_address[15];
    int packet_size;
    int ttl;
    int timeout;
} PingTestConfig;

// Function to handle the ping logic
void perform_ping(PingTestConfig config) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[config.packet_size];
    struct timeval tv;
    int sent, received;
    int result;

    // Create a raw socket for ICMP
    if ((sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    // Configure the socket timeout
    tv.tv_sec = config.timeout;
    tv.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, (const char*)&tv, sizeof(tv));

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(config.ip_address);

    // Send an ICMP echo request
    memset(buffer, 0, config.packet_size);
    sent = sendto(sockfd, buffer, config.packet_size, 0, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (sent < 0) {
        perror("Send failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    // Receive an ICMP echo response
    socklen_t addr_len = sizeof(server_addr);
    received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr*)&server_addr, &addr_len);
    if (received < 0) {
        perror("Receive failed");
        close(sockfd);
        exit(EXIT_FAILURE);
    } else {
        printf("Ping to %s successful! Bytes received: %d\n", config.ip_address, received);
    }

    close(sockfd);
}

// Function to display help on usage
void display_help() {
    printf("Futuristic Network Ping Test Usage:\n");
    printf("pingtest <IP | hostname> <packet size> <TTL> <timeout>\n");
    printf("Parameters:\n");
    printf("  <IP | hostname> : Destination IP address or hostname to ping\n");
    printf("  <packet size>   : Size of the ICMP packet to send\n");
    printf("  <TTL>           : Time to live for packets sent\n");
    printf("  <timeout>       : Time to wait for response in seconds\n");
    exit(EXIT_FAILURE);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 5) {
        display_help();
    }

    PingTestConfig config;
    strcpy(config.ip_address, argv[1]);
    config.packet_size = atoi(argv[2]);
    config.ttl = atoi(argv[3]);
    config.timeout = atoi(argv[4]);

    // Set the desired TTL value
    int rawsock;
    if ((rawsock = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    if (setsockopt(rawsock, IPPROTO_IP, IP_TTL, &config.ttl, sizeof(config.ttl)) < 0) {
        perror("Set TTL failed");
        close(rawsock);
        exit(EXIT_FAILURE);
    }
    close(rawsock);

    printf("Starting ping test for IP: %s with packet size: %d, TTL: %d, timeout: %d seconds...\n",
           config.ip_address, config.packet_size, config.ttl, config.timeout);

    // Perform the ping test
    perform_ping(config);

    return 0;
}