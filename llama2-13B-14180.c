//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    int i = 0;
    int status = 0;
    char buffer[1024];

    while (i < PORT_RANGE) {
        // Create a socket
        int client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("socket creation failed");
            break;
        }

        // Connect to the server
        if (connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connection failed");
            close(client_sock);
            break;
        }

        // Send a SYN packet to the server
        send(client_sock, "SYN", 3, 0);

        // Receive the response from the server
        recv(client_sock, buffer, 1024, 0);

        // Check if the response is a SYN-ACK packet
        if (buffer[0] == 'S' && buffer[1] == 'Y' && buffer[2] == 'N' && buffer[3] == 'A' && buffer[4] == 'K') {
            // If the response is a SYN-ACK packet, then we have a connection
            status = 1;
            break;
        }

        // If the response is not a SYN-ACK packet, then close the connection
        close(client_sock);
        i++;
    }

    // Print the results
    if (status == 1) {
        printf("Port %d is open\n", server_addr.sin_port);
    } else {
        printf("Port %d is closed\n", server_addr.sin_port);
    }

    close(sock);
    return 0;
}