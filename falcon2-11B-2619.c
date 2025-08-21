//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>
#include <string.h>

// Function to print the IP address and port number of a socket
void print_ip_port(int sockfd) {
    struct sockaddr_in sock_addr;
    int sock_len = sizeof(struct sockaddr_in);

    if (getpeername(sockfd, (struct sockaddr *) &sock_addr, &sock_len) < 0) {
        printf("Error getting peer address\n");
        return;
    }

    printf("IP Address: %s\n", inet_ntoa(sock_addr.sin_addr));
    printf("Port Number: %d\n", ntohs(sock_addr.sin_port));
}

// Function to print the TCP header of a network packet
void print_tcp_header(char *packet) {
    unsigned char *ptr = (unsigned char *) packet;

    printf("TCP Header:\n");
    printf("Source Port: %d\n", ntohs(*(short *) ptr));
    ptr += 2;
    printf("Destination Port: %d\n", ntohs(*(short *) ptr));
    ptr += 2;
    printf("Sequence Number: %d\n", ntohs(*(short *) ptr));
    ptr += 2;
    printf("Acknowledge Number: %d\n", ntohs(*(short *) ptr));
    ptr += 2;
    printf("Data Offset: %d\n", *ptr);
    ptr++;
    printf("Reserved: %d\n", *ptr);
    ptr++;
    printf("Flags: %d\n", *ptr);
    ptr++;
    printf("Window: %d\n", ntohs(*(short *) ptr));
    ptr += 2;
    printf("Checksum: %d\n", *ptr);
    ptr++;
    printf("Urgent Pointer: %d\n", ntohs(*(short *) ptr));
    ptr += 2;
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Bind the socket to an IP address and port number
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        printf("Error listening on socket\n");
        return 1;
    }

    while (1) {
        // Accept a new connection
        int new_fd = accept(sockfd, NULL, NULL);
        if (new_fd < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        // Read data from the connection
        char packet[65535];
        int bytes_read = read(new_fd, packet, sizeof(packet));
        if (bytes_read <= 0) {
            printf("Error reading from connection\n");
            close(new_fd);
            continue;
        }

        // Print the IP address and port number of the connection
        print_ip_port(new_fd);

        // Print the TCP header of the packet
        print_tcp_header(packet);

        // Close the connection
        close(new_fd);
    }

    return 0;
}