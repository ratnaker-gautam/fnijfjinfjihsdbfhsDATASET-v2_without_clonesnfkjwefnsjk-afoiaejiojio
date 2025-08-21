//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 

int main(int argc, char *argv[]) {

    int sock, port;
    struct sockaddr_in server_addr;
    char hostname[100];
    char *port_list = "5555-65535";

    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 0;
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // any available port
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        return 1;
    }

    // Print the hostname and port of the server
    printf("Connected to %s on port %d\n", inet_ntoa(server_addr.sin_addr), ntohs(server_addr.sin_port));

    // Get the list of available ports
    port_list = strdup(port_list);
    char *token;
    int i = 0;
    while ((token = strtok(port_list, " ")) != NULL) {
        if (atol(token) >= 1024 && atol(token) <= 65535) {
            port = atol(token);
            if (is_port_open(sock, port)) {
                printf("Port %d is open\n", port);
                i++;
            }
        }
    }

    // Print the number of open ports found
    printf("Found %d open ports\n", i);

    // Close the socket
    close(sock);

    return 0;
}

int is_port_open(int sock, int port) {
    struct sockaddr_in server_addr;
    socklen_t len = sizeof(server_addr);
    int result;

    // Send a SYN packet to the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    result = sendto(sock, NULL, 0, 0, (struct sockaddr *)&server_addr, len);
    if (result < 0) {
        perror("sendto failed");
        return 1;
    }

    // Wait for a response
    char buffer[1024];
    result = recvfrom(sock, buffer, 1024, 0, NULL, NULL);
    if (result < 0) {
        perror("recvfrom failed");
        return 1;
    }

    // Check if the response is a SYN/ACK packet
    if (buffer[0] != 0x13 && buffer[0] != 0x15) {
        return 1;
    }

    // If the response is a SYN/ACK packet, the port is open
    return 0;
}