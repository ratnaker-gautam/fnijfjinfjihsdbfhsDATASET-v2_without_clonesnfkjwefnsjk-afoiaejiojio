//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: ephemeral
/*
 * A unique C port scanner example program in an ephemeral style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_RANGE 1024 // range of ports to scan
#define PORT_MAX 65535 // maximum port number

int main(int argc, char *argv[]) {
    // parse command-line arguments
    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    char *ip_address = argv[1];
    int ip_addr = inet_addr(ip_address);
    if (ip_addr == INADDR_NONE) {
        printf("Invalid IP address: %s\n", ip_address);
        return 1;
    }

    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // initialize address structure
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT_RANGE);
    addr.sin_addr.s_addr = ip_addr;

    // loop through the port range
    for (int i = PORT_RANGE; i <= PORT_MAX; i++) {
        // set the port number
        addr.sin_port = htons(i);

        // attempt to connect to the port
        if (connect(sock, (struct sockaddr *) &addr, sizeof(addr)) == 0) {
            printf("Port %d is open\n", i);
        }

        // sleep for a small amount of time to avoid flooding the target machine
        usleep(10000);
    }

    // close the socket
    close(sock);

    return 0;
}