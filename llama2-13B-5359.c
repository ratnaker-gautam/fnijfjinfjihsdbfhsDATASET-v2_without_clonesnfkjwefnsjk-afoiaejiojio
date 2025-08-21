//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan
#define IP_ADDRESS "192.168.1.100" // IP address to scan

int main(int argc, char *argv[]) {
    int sock, port, i, j;
    struct sockaddr_in server_addr;
    char buffer[256];

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set IP address and port range
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    server_addr.sin_port = htons(0); // random port

    // init port range
    for (port = 1; port < PORT_RANGE; port++) {
        // connect to server
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            continue;
        }

        // send SYN packet
        send(sock, "SYN", 3, 0);

        // receive RST packet
        recv(sock, buffer, 256, 0);

        // check if RST packet received
        if (buffer[0] == 'R' && buffer[1] == 'S') {
            // port is open
            printf("Port %d is open\n", port);
        }

        // close connection
        close(sock);
    }

    // clean up
    close(sock);

    return 0;
}