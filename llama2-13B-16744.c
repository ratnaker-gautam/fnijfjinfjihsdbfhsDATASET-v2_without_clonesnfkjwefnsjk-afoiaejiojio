//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

int main() {
    int sock;
    struct port_info ports[10];
    int i, j;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the port list
    for (i = 0; i < 10; i++) {
        ports[i].port = i + 1;
        ports[i].host = calloc(1, strlen("127.0.0.1") + 1);
        sprintf(ports[i].host, "127.0.0.1:%d", ports[i].port);
    }

    // Scan the ports
    for (i = 0; i < 10; i++) {
        for (j = ports[i].port; j < ports[i].port + PORT_RANGE; j++) {
            // Send a SYN packet to the target port
            struct sockaddr_in server_addr;
            server_addr.sin_family = AF_INET;
            server_addr.sin_port = htons(j);
            server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
            if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
                perror("connect failed");
                exit(EXIT_FAILURE);
            }

            // Receive a SYN-ACK packet
            char buffer[1024];
            recv(sock, buffer, 1024, 0);

            // Check if the port is open
            if (strstr(buffer, "OPEN") != NULL) {
                printf("Port %d is open\n", j);
            }

            // Close the connection
            close(sock);
        }
    }

    // Clean up
    for (i = 0; i < 10; i++) {
        free(ports[i].host);
    }

    return 0;
}