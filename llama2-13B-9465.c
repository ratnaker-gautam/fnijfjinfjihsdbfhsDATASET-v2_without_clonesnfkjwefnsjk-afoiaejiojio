//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOST_LEN 100
#define MAX_PORT_LEN 10

// Define a structure to represent a host and port
typedef struct {
    char host[MAX_HOST_LEN];
    short port;
} host_port;

// Function to scan a range of IP addresses and ports
void scan_range(int sock, char *start_ip, char *end_ip, short start_port, short end_port) {
    // Iterate over the range of IP addresses and ports
    for (int i = 0; i < (end_ip - start_ip); i++) {
        // Create a host_port structure for the current IP address and port
        host_port current;
        current.host[0] = start_ip[i];
        current.port = start_port + i;

        // Check if the port is open
        if (connect(sock, (struct sockaddr *)&current, sizeof(current)) == 0) {
            printf("Port %d on %s is open\n", current.port, current.host);
        }
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set the IP address and port range to scan
    char start_ip[] = "192.168.1.1";
    char end_ip[] = "192.168.1.254";
    short start_port = 22, end_port = 80;

    // Scan the range of IP addresses and ports
    scan_range(sock, start_ip, end_ip, start_port, end_port);

    close(sock);
    return 0;
}