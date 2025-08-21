//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

// Function to print the banner
void print_banner(void) {
    printf("🔍 Port Scanning Tool v1.0 by GeniusBoy\n");
    printf("🔎 Scanning ports %d to %d...\n", PORT_RANGE, PORT_RANGE);
}

// Function to scan a single port
int scan_port(int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(EXIT_FAILURE);
    }

    // Send a SYN packet to the server
    char send_buf = (char)0x53; // SYN packet
    send(sock, &send_buf, 1, 0);

    // Wait for the server's response
    char recv_buf = 0;
    recv(sock, &recv_buf, 1, 0);

    // Check if the server responded with a SYN-ACK packet
    if (recv_buf != (char)0x53) {
        perror("Server did not respond with SYN-ACK");
        exit(EXIT_FAILURE);
    }

    // Close the socket
    close(sock);

    return 0; // If the port is open, return 0
}

int main(int argc, char *argv[]) {
    print_banner();

    // Scan the range of ports
    for (int i = 0; i < PORT_RANGE; i++) {
        int port = htons(i + 1);
        if (scan_port(port) == 0) {
            printf("Port %d is open\n", port);
        }
    }

    return 0;
}