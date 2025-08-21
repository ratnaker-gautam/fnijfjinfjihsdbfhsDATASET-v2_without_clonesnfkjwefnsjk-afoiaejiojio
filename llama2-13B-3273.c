//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 /* range of ports to scan, starting from 1024 */

int main(int argc, char *argv[]) {
    int sock, port, i, j;
    struct sockaddr_in server_addr;
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <target_ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set up the server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // listen on all available ports
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // loop through the port range and scan for open ports
    for (port = 1; port < PORT_RANGE; port++) {
        // create a socket for the current port
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            continue;
        }

        // connect to the target host and port
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            close(sock);
            continue;
        }

        // send a packet to the target host and port
        send(sock, "Hello, world!", 13, 0);

        // receive a packet from the target host and port
        recv(sock, buffer, 256, 0);

        // check if the packet was received successfully
        if (recv(sock, buffer, 256, 0) < 0) {
            perror("recv failed");
            close(sock);
            continue;
        }

        // print the open port and IP address
        printf("%d (%s)\n", ntohs(server_addr.sin_port), inet_ntoa(server_addr.sin_addr));

        // close the socket
        close(sock);
    }

    // close the listening socket
    close(sock);

    return 0;
}