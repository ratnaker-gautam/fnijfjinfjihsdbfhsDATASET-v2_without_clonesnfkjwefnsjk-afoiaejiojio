//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *host;
};

void init_ports(struct port_info *ports, int num_ports) {
    int i;

    for (i = 0; i < num_ports; i++) {
        ports[i].port = htons(i + 1);
        ports[i].host = "127.0.0.1";
    }
}

void scan_ports(struct port_info *ports, int num_ports) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    init_ports(ports, num_ports);

    for (int i = 0; i < num_ports; i++) {
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr(ports[i].host);
        server_addr.sin_port = htons(ports[i].port);

        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("connection failed");
            continue;
        }

        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        read(client_sock, buffer, 256);
        printf("Port %d is open on %s\n", ports[i].port, ports[i].host);

        close(client_sock);
        close(sock);
    }
}

int main() {
    struct port_info ports[10];
    int num_ports = 10;

    init_ports(ports, num_ports);

    scan_ports(ports, num_ports);

    return 0;
}