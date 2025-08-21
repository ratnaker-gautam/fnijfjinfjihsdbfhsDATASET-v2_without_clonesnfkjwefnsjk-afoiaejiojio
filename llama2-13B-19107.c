//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };
    int ret = bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Set up the port range to scan
    int start_port = 1025;
    int end_port = 65535;

    // Scan for open ports
    for (int port = start_port; port <= end_port; port++) {
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(port),
            .sin_addr.s_addr = INADDR_ANY
        };
        socklen_t client_len = sizeof(client_addr);
        int client_fd = connect(sock, (struct sockaddr *)&client_addr, client_len);
        if (client_fd < 0) {
            perror("connect failed");
            continue;
        }

        // Send a magic packet to the open port
        char magic_packet[] = "Hello, world!";
        send(client_fd, magic_packet, strlen(magic_packet), 0);

        // Receive the response (if any)
        char buffer[1024];
        recv(client_fd, buffer, 1024, 0);

        // Print the response (if any)
        if (buffer[0] != '\0') {
            printf("Received response from port %d: %s\n", port, buffer);
        }

        // Close the client socket
        close(client_fd);
    }

    // Close the server socket
    close(sock);

    return 0;
}