//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 64

struct host_info {
    char host[MAX_HOST_LEN];
    int port;
};

void init_hosts(struct host_info *hosts, int num_hosts) {
    int i;
    for (i = 0; i < num_hosts; i++) {
        hosts[i].host[0] = 0;
        hosts[i].port = rand() % PORT_RANGE + 1;
    }
}

int main() {
    int sock;
    struct host_info hosts[10];
    int num_hosts = 10;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up hosts list
    init_hosts(hosts, num_hosts);

    // Iterate over hosts and scan ports
    int i;
    for (i = 0; i < num_hosts; i++) {
        char *host = hosts[i].host;
        int port = hosts[i].port;

        // Connect to host and port
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, host, &server_addr.sin_addr);

        // Check if connection successful
        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connection failed");
            continue;
        }

        // Send and receive data
        char buffer[1024];
        send(sock, "Hello, world!", 13, 0);
        recv(sock, buffer, 1024, 0);

        // Print result
        printf("Host: %s, Port: %d, Data: %s\n", host, port, buffer);

        // Close connection
        close(sock);
    }

    return 0;
}