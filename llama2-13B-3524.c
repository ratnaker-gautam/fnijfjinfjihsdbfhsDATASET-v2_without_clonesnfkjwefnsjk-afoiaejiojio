//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_CONNECTIONS 1024
#define MAX_PORT_RANGE 65536

struct connection {
    int sock;
    struct sockaddr_in address;
    bool valid;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    struct connection *connections = calloc(MAX_CONNECTIONS, sizeof(struct connection));
    if (!connections) {
        perror("calloc");
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        free(connections);
        return 1;
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_port = htons(80);
    inet_pton(AF_INET, argv[1], &address.sin_addr);

    printf("Scanning port %d on %s...\n", address.sin_port, argv[1]);

    for (int i = 0; i < MAX_PORT_RANGE; i++) {
        struct connection *conn = connections;
        if (i % 100 == 0) {
            printf(". ");
        }

        if (connect(sock, (struct sockaddr *)&address, sizeof(address)) == 0) {
            conn->sock = sock;
            conn->address = address;
            conn->valid = true;
            printf("Port %d is open on %s\n", address.sin_port, argv[1]);
        } else {
            conn->valid = false;
            printf("Port %d is closed on %s\n", address.sin_port, argv[1]);
        }

        conn++;
    }

    close(sock);
    free(connections);

    return 0;
}