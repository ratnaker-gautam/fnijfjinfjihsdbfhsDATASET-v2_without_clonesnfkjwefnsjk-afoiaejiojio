//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, from 1024 to 65535

void scan_ports(int start, int end) {
    int sock, port;
    char buffer[256];
    struct sockaddr_in server_addr;

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // set the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any port
    server_addr.sin_addr.s_addr = INADDR_ANY; // any IP address

    // set the port range to scan
    start = ntohs(start);
    end = ntohs(end);

    // scan the ports
    for (port = start; port <= end; port++) {
        // create a socket and connect to the server
        if ((connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0)) {
            // if the port is open, print a message
            if (port == htons(0)) {
                printf("Hey there, port %d! You're looking pretty open today. 😉\n", port);
            } else {
                printf("Ooh, port %d is looking a little lonely today. Maybe it needs some company? 😔\n", port);
            }
        } else {
            // if the port is closed, print a message
            printf("Port %d is closed, but don't worry, I won't tell anyone. 😜\n", port);
        }
    }

    // close the socket
    close(sock);
}

int main() {
    // scan the range of ports from 1024 to 65535
    scan_ports(1024, 65535);

    return 0;
}