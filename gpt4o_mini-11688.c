//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_PORT 65535
#define TIMEOUT 1
#define TARGET_IP "192.168.1.1"

void scan_port(const char *ip, int port);
void print_line(char character, int length);

int main() {
    char target_ip[16];
    int port;
    
    printf("Ahoy! Welcome to the Port Scanning Adventure!\n");
    printf("We shall embark on a journey to explore the vastness of ports.\n");
    
    // Request user input for target IP address
    printf("Enter the IP address to scan (or press enter for default %s): ", TARGET_IP);
    fgets(target_ip, sizeof(target_ip), stdin);
    
    // Remove the newline character added by fgets
    target_ip[strcspn(target_ip, "\n")] = 0;
    
    if (strlen(target_ip) == 0) {
        strncpy(target_ip, TARGET_IP, sizeof(target_ip));
    }
    
    print_line('=', 50);
    printf("Scanning the mighty shores of %s...\n", target_ip);
    
    // Loop through the port range and scan each port
    for (port = 1; port <= MAX_PORT; port++) {
        scan_port(target_ip, port);
    }
    
    print_line('=', 50);
    printf("The journey has reached its end. Safe travels!\n");
    
    return 0;
}

void scan_port(const char *ip, int port) {
    int sock;
    struct sockaddr_in server_addr;
    fd_set read_fds;
    struct timeval tv;
    int result;
    
    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return;
    }
    
    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(ip);
    server_addr.sin_port = htons(port);
    
    // Set socket to non-blocking mode
    fcntl(sock, F_SETFL, O_NONBLOCK);
    
    // Attempt to connect
    result = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    
    // Check if the connection was successful
    if (result < 0 && errno != EINPROGRESS) {
        close(sock);
        return; // Port is closed
    }
    
    // Configure timeout
    tv.tv_sec = TIMEOUT;
    tv.tv_usec = 0;
    FD_ZERO(&read_fds);
    FD_SET(sock, &read_fds);
    
    // Wait for the connection to complete
    result = select(sock + 1, &read_fds, NULL, NULL, &tv);
    
    if (result > 0) {
        // If the socket is ready, the port is open
        if (FD_ISSET(sock, &read_fds)) {
            printf("[+] Port %d is OPEN!\n", port);
        }
    } else {
        // Connection timed out or port is closed
        close(sock);
        return;
    }
    
    // Clean up the socket
    close(sock);
}

void print_line(char character, int length) {
    for (int i = 0; i < length; i++) {
        printf("%c", character);
    }
    printf("\n");
}