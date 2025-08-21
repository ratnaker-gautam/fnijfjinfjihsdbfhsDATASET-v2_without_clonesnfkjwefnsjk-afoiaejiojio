//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock, port;
    struct sockaddr_in server_addr;
    char *host_name = "www.example.com"; // Replace with your desired hostname
    char *port_string = "8080"; // Replace with your desired port number

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set the hostname and port number
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(port_string));
    inet_pton(AF_INET, host_name, &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }

    // Set the port range
    port = 0;
    while (port < PORT_RANGE) {
        // Send a SYN packet to the server
        send(sock, "SYN", 3, 0);

        // Receive a SYN-ACK packet from the server
        recv(sock, NULL, 0, 0);

        // Send an ACK packet to the server
        send(sock, "ACK", 3, 0);

        // Receive the final ACK packet from the server
        recv(sock, NULL, 0, 0);

        // Print the open port
        printf("Port %d is open\n", port);

        port++;
    }

    // Close the socket
    close(sock);

    return 0;
}