//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan

int main(void) {
    int sock, port;
    struct sockaddr_in server;
    char *host = "www.example.com"; // change me

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set address and port
    server.sin_family = AF_INET;
    server.sin_port = htons(80); // change me
    inet_pton(AF_INET, host, &server.sin_addr);

    // connect to server
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // scan ports
    for (port = 1; port <= PORT_RANGE; port++) {
        char port_str[10];
        snprintf(port_str, 10, "%d", port);
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket creation failed");
            exit(EXIT_FAILURE);
        }

        // send SYN packet to server
        send(sock, "SYN", 3, 0);

        // wait for response
        char buff[1024];
        recv(sock, buff, 1024, 0);

        // check if response is ACK
        if (buff[0] == 'A') {
            printf("Port %d is open\n", port);
        } else {
            printf("Port %d is closed\n", port);
        }

        // close socket
        close(sock);
    }

    // close connection
    close(sock);

    return 0;
}