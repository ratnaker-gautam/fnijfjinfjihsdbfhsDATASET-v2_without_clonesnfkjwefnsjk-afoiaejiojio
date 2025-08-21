//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

struct port_stats {
    int port;
    int num_connections;
    int cumulative_bytes;
};

int main(int argc, char *argv[]) {
    struct port_stats *ports;
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <host>\n", argv[0]);
        return 1;
    }

    ports = calloc(PORT_RANGE, sizeof(struct port_stats));
    if (!ports) {
        perror("calloc");
        return 2;
    }

    for (int i = 0; i < PORT_RANGE; i++) {
        ports[i].port = htons(i);
        ports[i].num_connections = 0;
        ports[i].cumulative_bytes = 0;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(3);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(4);
    }

    for (int i = 0; i < MAX_CONNECTIONS; i++) {
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            break;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle the connection
        while (1) {
            read(client_sock, buffer, 1024);
            if (buffer[0] == '\0') {
                break;
            }

            // Update statistics for the current port
            ports[ntohs(client_addr.sin_port)].num_connections++;
            ports[ntohs(client_addr.sin_port)].cumulative_bytes += strlen(buffer);
        }

        close(client_sock);
    }

    // Print statistics for each port
    for (int i = 0; i < PORT_RANGE; i++) {
        printf("%d: %d connections, %d bytes\n",
               i, ports[i].num_connections, ports[i].cumulative_bytes);
    }

    free(ports);
    close(sock);
    return 0;
}