//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/if.h>

/* Constants */
#define MAX_PACKET_SIZE 1024
#define SERVER_PORT 5555
#define SERVER_IP "192.168.1.1"

/* Global variables */
int sockfd;
struct sockaddr_in server_addr;

/* Function to initialize the socket and connect to the server */
int init_socket() {
    // Create a socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        return -1;
    }

    return 0;
}

/* Function to send a packet to the server */
int send_packet(char *packet) {
    // Send the packet
    int len = strlen(packet);
    if (send(sockfd, packet, len, 0) < 0) {
        perror("send");
        return -1;
    }

    return 0;
}

/* Function to receive a packet from the server */
int receive_packet(char *packet) {
    // Receive the packet
    int len = recv(sockfd, packet, MAX_PACKET_SIZE, 0);
    if (len < 0) {
        perror("recv");
        return -1;
    }

    return len;
}

/* Function to close the socket */
void close_socket() {
    close(sockfd);
}

/* Main function */
int main() {
    // Initialize the socket
    if (init_socket() < 0) {
        return -1;
    }

    // Send a takeoff command
    char packet[MAX_PACKET_SIZE];
    strcpy(packet, "takeoff");
    send_packet(packet);

    // Receive a confirmation packet
    receive_packet(packet);

    // Send a forward command
    strcpy(packet, "forward");
    send_packet(packet);

    // Receive a confirmation packet
    receive_packet(packet);

    // Send a land command
    strcpy(packet, "land");
    send_packet(packet);

    // Receive a confirmation packet
    receive_packet(packet);

    // Close the socket
    close_socket();

    return 0;
}