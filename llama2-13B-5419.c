//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan

void print_port_status(int port) {
    if (port == 0) {
        printf("Port %d is closed\n", port);
    } else if (port == 1) {
        printf("Port %d is open and listening\n", port);
    } else {
        printf("Port %d is open but not listening\n", port);
    }
}

int main() {
    int sock, port;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    char *server_ip = "192.168.1.1"; // replace with your target IP

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set address and port of the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080); // replace with your target port
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, client_len) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // iterate over the range of ports to scan
    for (port = 1; port <= PORT_RANGE; port++) {
        // send a SYN packet to the server to check if it's open
        if (send(sock, (void *)&port, sizeof(int), 0) < 0) {
            perror("sending SYN packet failed");
            continue;
        }

        // receive the response from the server
        char buffer[2048];
        socklen_t len = sizeof(buffer);
        if (recv(sock, (void *)buffer, len, 0) < 0) {
            perror("receiving response failed");
            continue;
        }

        // print the status of the port
        print_port_status(ntohs(buffer));
    }

    // close the socket
    close(sock);
    return 0;
}