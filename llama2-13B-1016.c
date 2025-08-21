//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

struct host_info {
    int port;
    char host[MAX_HOST_LEN];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct host_info *hosts = malloc(PORT_RANGE * sizeof(struct host_info));
    if (!hosts) {
        perror("memory allocation failed");
        exit(EXIT_FAILURE);
    }

    int i, j;
    for (i = 0; i < PORT_RANGE; i++) {
        hosts[i].port = htons(i + 1);
        hosts[i].host[0] = '\0';
    }

    // Start scanning
    for (i = 0; i < PORT_RANGE; i++) {
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(hosts[i].port);
        inet_pton(AF_INET, hosts[i].host, &server_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connect failed");
            continue;
        }

        // Send a packet and wait for a response
        char packet[1024];
        packet[0] = 0x01; // Magic number
        packet[1] = 0x02; // Command (0x02 = scan)
        packet[2] = 0x00; // Reserved
        packet[3] = 0x00; // Reserved
        packet[4] = hosts[i].port; // Port number
        packet[5] = 0x00; // Reserved
        packet[6] = 0x00; // Reserved
        send(sock, packet, 7, 0);

        char buffer[1024];
        recv(sock, buffer, 1024, 0);

        // Parse the response
        char *ptr = buffer;
        int response = *ptr++;
        if (response == 0x01) {
            // Port is open
            printf("Port %d is open on %s\n", hosts[i].port, hosts[i].host);
        } else {
            // Port is closed
            printf("Port %d is closed on %s\n", hosts[i].port, hosts[i].host);
        }
    }

    // Clean up
    for (i = 0; i < PORT_RANGE; i++) {
        shutdown(sock, SHUT_RD);
        close(sock);
    }

    free(hosts);

    return 0;
}