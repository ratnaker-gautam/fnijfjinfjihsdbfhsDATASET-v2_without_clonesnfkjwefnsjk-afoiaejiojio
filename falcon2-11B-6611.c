//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Function to create a socket and bind it to a port
int create_socket(int port) {
    int sockfd;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        exit(1);
    }

    return sockfd;
}

// Function to receive network packets
int receive_packet(int sockfd, char *buf, int size) {
    int len = recvfrom(sockfd, buf, size, 0, NULL, NULL);
    if (len == -1) {
        perror("recvfrom");
        exit(1);
    }
    return len;
}

// Function to send a packet
int send_packet(int sockfd, char *buf, int size) {
    int len = sendto(sockfd, buf, size, 0, NULL, NULL);
    if (len == -1) {
        perror("sendto");
        exit(1);
    }
    return len;
}

int main() {
    int sockfd;
    int port = 5000;

    // Create a socket and bind it to the specified port
    sockfd = create_socket(port);
    if (sockfd == -1) {
        perror("create_socket");
        exit(1);
    }

    char buf[1024];
    int size = sizeof(buf);

    // Receive packets from the socket
    while (1) {
        int len = receive_packet(sockfd, buf, size);
        if (len == -1) {
            perror("receive_packet");
            exit(1);
        }

        // Print the received packet
        printf("Received packet: %s\n", buf);
    }

    // Send a packet back to the sender
    char packet[] = "Hello, this is a packet sent from the server.";
    send_packet(sockfd, packet, sizeof(packet));

    return 0;
}