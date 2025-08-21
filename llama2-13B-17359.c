//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan

int main(int argc, char *argv[]) {
    int sock = 0, port = 0, i = 0;
    struct sockaddr_in server_addr;
    char buffer[256];

    // check if user provided any arguments
    if (argc < 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    // parse target IP address
    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        perror("inet_pton() failed");
        return 1;
    }

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    // set up the server address
    server_addr.sin_port = htons(0); // use a random port
    server_addr.sin_family = AF_INET;

    // connect to the target host
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        return 1;
    }

    // scan for open ports
    for (i = 1; i < PORT_RANGE; i++) {
        // send a SYN packet to the target host on port i
        if (send(sock, &i, 1, 0) < 0) {
            perror("send() failed");
            return 1;
        }

        // receive a response from the target host
        recv(sock, buffer, 256, 0);

        // check if the port is open
        if (ntohs(buffer) == i) {
            printf("Port %d is open on %s\n", i, inet_ntoa(server_addr.sin_addr));
        }
    }

    // close the socket
    close(sock);

    return 0;
}