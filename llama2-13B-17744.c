//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BRAVE_PORT_RANGE 1024

struct brave_port {
    int port;
    char *host;
};

void brave_init_ports(struct brave_port *ports, int count) {
    int i;
    for (i = 0; i < count; i++) {
        ports[i].port = BRAVE_PORT_RANGE + i;
        ports[i].host = "localhost";
    }
}

int brave_scan_ports(struct brave_port *ports, int count) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        return 1;
    }

    brave_init_ports(ports, count);

    for (int i = 0; i < count; i++) {
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(ports[i].port);
        server_addr.sin_addr.s_addr = inet_addr(ports[i].host);

        if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("bind failed");
            continue;
        }

        listen(sock, 3);

        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        bzero(buffer, 256);
        read(client_sock, buffer, 255);
        printf("Received message from %s:%d: %s\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port), buffer);

        close(client_sock);
    }

    close(sock);

    return 0;
}

int main(int argc, char *argv[]) {
    struct brave_port ports[BRAVE_PORT_RANGE];
    int count = BRAVE_PORT_RANGE;

    brave_init_ports(ports, count);

    if (brave_scan_ports(ports, count) != 0) {
        printf("Port scanning failed\n");
        return 1;
    }

    return 0;
}