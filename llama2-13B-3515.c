//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <stdlib.h>
#include <unistd.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void init_ports(struct port_info *ports, int num_ports) {
    int i;
    for (i = 0; i < num_ports; i++) {
        ports[i].port = i + 1;
        ports[i].host = NULL;
    }
}

void scan_ports(struct port_info *ports, int num_ports) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int rv;

    for (int i = 0; i < num_ports; i++) {
        // Create a socket
        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket failed");
            exit(EXIT_FAILURE);
        }

        // Set up the server address
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
        server_addr.sin_port = htons(ports[i].port);

        // Bind the socket to the address and port
        if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind failed");
            exit(EXIT_FAILURE);
        }

        // Listen for incoming connections
        if (listen(sock, 3) < 0) {
            perror("listen failed");
            exit(EXIT_FAILURE);
        }

        // Accept an incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Get the client's address and port
        inet_ntop(AF_INET, &client_addr.sin_addr, ports[i].host, sizeof(ports[i].host));
        ports[i].port = ntohs(client_addr.sin_port);

        // Close the sockets
        close(sock);
        close(client_sock);
    }
}

int main() {
    struct port_info ports[PORT_RANGE];
    int num_ports = PORT_RANGE;

    init_ports(ports, num_ports);

    scan_ports(ports, num_ports);

    return 0;
}