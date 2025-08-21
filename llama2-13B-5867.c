//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    const char *name;
};

void print_port_list(struct port_info ports[]) {
    int i;
    for (i = 0; i < PORT_RANGE; i++) {
        if (ports[i].port != 0) {
            printf("%3d: %s\n", ports[i].port, ports[i].name);
        }
    }
}

int main() {
    struct port_info ports[PORT_RANGE];
    int sock, i, port;
    char buffer[1024];

    // Initialize port list
    for (i = 0; i < PORT_RANGE; i++) {
        ports[i].port = 0;
        ports[i].name = NULL;
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send SYN packet to open connection
    send(sock, "SYN", 3, 0);

    // Wait for response
    recv(sock, buffer, 1024, 0);

    // Parse response
    char *ptr = strtok(buffer, " ");
    while (ptr != NULL && ports[i].port == 0) {
        // Extract port and name
        ports[i].port = atoi(ptr);
        ports[i].name = strtok(NULL, " ");

        // Check if port is open
        if (ports[i].port == 0) {
            printf("Port %d is closed\n", ports[i].port);
        } else {
            printf("Port %d is open\n", ports[i].port);
        }

        // Increment index
        i++;
        ptr = strtok(NULL, " ");
    }

    // Close connection
    shutdown(sock, SHUT_RDWR);
    close(sock);

    // Print port list
    print_port_list(ports);

    return 0;
}