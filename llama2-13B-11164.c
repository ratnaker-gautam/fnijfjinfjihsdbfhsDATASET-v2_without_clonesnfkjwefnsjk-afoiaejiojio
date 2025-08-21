//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1-1024)
#define IP_ADDRESS "192.168.1.100" // IP address to scan

void scan_ports(int sock, struct sockaddr_in *server_addr) {
    int i, port;
    socklen_t address_len = sizeof(server_addr->sin_addr);
    char buffer[256];

    for (i = 1; i <= PORT_RANGE; i++) {
        port = htons(i);
        server_addr->sin_port = port;
        if (connect(sock, server_addr, sizeof(server_addr)) == 0) {
            // connection established, print the port number
            printf("%d is open\n", ntohs(server_addr->sin_port));
            close(sock);
        } else {
            // connection failed, try the next port
            printf("%d is closed or filtered\n", ntohs(port));
        }
    }
}

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set the IP address and port range to scan
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    server_addr.sin_port = htons(80); // default port for HTTP

    // scan the specified IP address and port range
    scan_ports(sock, &server_addr);

    // close the socket
    close(sock);

    return 0;
}