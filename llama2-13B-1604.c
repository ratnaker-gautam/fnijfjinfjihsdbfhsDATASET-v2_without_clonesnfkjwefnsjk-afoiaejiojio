//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, starting from 1024

int main() {
    int sock, port;
    struct sockaddr_in server;
    char buffer[256];

    // create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // set the server address
    server.sin_family = AF_INET;
    server.sin_port = htons(0); // any port
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // connect to the server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connection failed");
        exit(1);
    }

    // send a SYN packet to the server to initiate the scan
    send(sock, "SYN", 3, 0);

    // loop through the port range
    for (port = 1; port < PORT_RANGE; port++) {
        // send a ACK packet to the server to check if the port is open
        send(sock, "ACK", 3, 0);

        // receive the response from the server
        recv(sock, buffer, 256, 0);

        // check if the port is open by checking the response
        if (buffer[0] == 'O') {
            printf("Port %d is open\n", port);
        } else {
            printf("Port %d is closed\n", port);
        }
    }

    // close the socket
    close(sock);

    return 0;
}