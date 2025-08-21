//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock = 0;
    struct sockaddr_in server_addr;
    socklen_t client_len = sizeof(server_addr);
    char buffer[1024];
    int port = 0;

    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 2;
    }

    // Set host IP address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the host
    if (connect(sock, (struct sockaddr *)&server_addr, client_len) < 0) {
        perror("Connection failed");
        return 3;
    }

    // Send SYN packet to the host
    send(sock, "SYN", 3, 0);

    // Receive SYN-ACK packet from the host
    recv(sock, buffer, 1024, 0);

    // Extract the port number from the SYN-ACK packet
    port = ntohs(inet_pton(AF_INET, buffer, &server_addr.sin_port));

    // Close the connection
    close(sock);

    // Print the discovered port
    printf("Port %d is open on %s\n", port, argv[1]);

    return 0;
}