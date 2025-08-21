//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

// The maximum number of ports to scan
#define MAX_PORTS 100

// An array of the ports to scan
unsigned short ports[] = {
    21, // FTP
    22, // SSH
    23, // Telnet
    25, // SMTP
    53, // DNS
    80, // HTTP
    443, // HTTPS
    3306, // MySQL
    5432, // PostgreSQL
    27017, // MongoDB
};

// The number of ports to scan
int num_ports = sizeof(ports) / sizeof(ports[0]);

// The target IP address
char *target_ip = "127.0.0.1";

// The function to scan a single port
int scan_port(unsigned short port) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        return -1;
    }
    
    // Set the socket options
    int optval = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));

    // Set the target IP address and port
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(target_ip);
    addr.sin_port = htons(port);

    // Connect to the target
    int ret = connect(sock, (struct sockaddr *)&addr, sizeof(addr));
    if (ret == -1) {
        // The port is closed
        close(sock);
        return 0;
    } else {
        // The port is open
        close(sock);
        return 1;
    }
}

// The main function
int main() {
    // Scan each port
    for (int i = 0; i < num_ports; i++) {
        int result = scan_port(ports[i]);
        if (result == 1) {
            printf("Port %d is open\n", ports[i]);
        } else if (result == 0){
            printf("Port %d is closed\n", ports[i]);
        }
    }

    return 0;
}