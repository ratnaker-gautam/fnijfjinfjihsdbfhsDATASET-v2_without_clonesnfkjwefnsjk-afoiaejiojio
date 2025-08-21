//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan (1024-65535)
#define IP_ADDRESS "192.168.1.100" // target IP address

// struct to store port and status
struct port_info {
    int port;
    char status; // 'O' for open, 'C' for closed, 'P' for filtered
};

// function to scan a port and print the result
void scan_port(int port) {
    struct sockaddr_in server_addr;
    socklen_t server_len = sizeof(server_addr);
    int client_fd;

    // create a socket
    client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd < 0) {
        perror("socket creation failed");
        return;
    }

    // set address and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, IP_ADDRESS, &server_addr.sin_addr);

    // connect to the server
    if (connect(client_fd, (struct sockaddr *)&server_addr, server_len) < 0) {
        perror("connect failed");
        return;
    }

    // send a SYN packet to the server
    char send_buf = 'S';
    send(client_fd, &send_buf, 1, 0);

    // receive a SYN-ACK packet from the server
    char recv_buf;
    recv(client_fd, &recv_buf, 1, 0);

    // check if the port is open or closed
    if (recv_buf == 'O') {
        // port is open, print the result
        printf("Port %d is open\n", port);
    } else if (recv_buf == 'C') {
        // port is closed, print the result
        printf("Port %d is closed\n", port);
    } else if (recv_buf == 'P') {
        // port is filtered, print the result
        printf("Port %d is filtered\n", port);
    } else {
        // unknown result, print an error message
        perror("Unknown result");
    }

    // close the socket
    close(client_fd);
}

int main() {
    // loop through the range of ports
    for (int i = 1; i <= PORT_RANGE; i++) {
        // scan the port and print the result
        scan_port(i);
    }

    return 0;
}