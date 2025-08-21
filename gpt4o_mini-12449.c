//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define MAX_PORTS 65535
#define MIN_PORT 1

// Function to elegantly print messages
void romantic_print(const char *message) {
    printf("\033[1;35m%s\033[0m\n", message); // Purple color for romance
}

// Function to check if a port is open
int is_port_open(const char *ip, int port) {
    int sock;
    struct sockaddr_in server;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        romantic_print("Oh dear, unable to create a socket!");
        return 0;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr(ip);

    // Set socket options for timeout
    struct timeval timeout;
    timeout.tv_sec = 1; // 1 second
    timeout.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeout, sizeof(timeout));

    // Attempt to connect
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        close(sock);
        return 0; // Port is closed
    }

    close(sock);
    return 1; // Port is open
}

// Function to scan ports for a given IP address
void scan_ports(const char *ip) {
    romantic_print("Oh my beloved, let's embark on an adventure to explore:");
    romantic_print("All ports of IP Address ");
    printf("\033[1;36m%s\033[0m\n", ip); // Cyan color for IP address

    for (int port = MIN_PORT; port <= MAX_PORTS; port++) {
        romantic_print("Checking port: ");
        printf("\033[1;33m%d\033[0m...\n", port); // Yellow color for port

        if (is_port_open(ip, port)) {
            romantic_print("Aha! The port is open, a secret door to treasures!");
            printf("\033[1;32mPort %d is open!\033[0m\n", port); // Green color for open port
        } else {
            romantic_print("Alas, the port remains closed, a mystery unsolved.");
        }
        
        // Adding a small pause for romantic effect
        struct timespec delay = {0, 200000000}; // 200 milliseconds
        nanosleep(&delay, NULL);
    }

    romantic_print("The scanning adventure has concluded, my heart is content.");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        romantic_print("Darling, please provide an IP Address to scan...");
        romantic_print("Usage: ./port_scanner <IP_ADDRESS>");
        return EXIT_FAILURE;
    }

    romantic_print("Welcome, love! ✨");
    romantic_print("Let us wander through the vast digital realm of");
    romantic_print("Ports and connections, uncovering the hidden secrets...");
    
    char *ip_address = argv[1];

    // Begin the romantic port scanning journey
    scan_ports(ip_address);

    romantic_print("Until we meet again, may your heart remain open!");
    return EXIT_SUCCESS;
}