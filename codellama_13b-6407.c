//Code Llama-13B DATASET v1.0 Category: Network Packet Monitoring ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, n;
    char recv_buf[MAX_PACKET_SIZE];
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);

    // Create a socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Set up the client address
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(12345);

    // Send a packet to the client
    n = sendto(sock, "Hello, client!", 13, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
    if (n < 0) {
        perror("sendto failed");
        exit(1);
    }

    // Receive a packet from the client
    n = recvfrom(sock, recv_buf, MAX_PACKET_SIZE, 0, (struct sockaddr *)&client_addr, &client_len);
    if (n < 0) {
        perror("recvfrom failed");
        exit(1);
    }

    printf("Received packet from client: %s\n", recv_buf);

    // Close the socket
    close(sock);

    return 0;
}