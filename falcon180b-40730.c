//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define MAX 65536
#define PORT_RANGE "1-65535"

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char *ip;
    int port_start, port_end;
    int port;
    int opt = 1;

    if (argc!= 3) {
        printf("Usage:./port_scanner <IP Address> <Port Range>\n");
        return 1;
    }

    ip = argv[1];
    port_start = atoi(PORT_RANGE);
    port_end = atoi(PORT_RANGE);

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == 0) {
        printf("Error creating socket\n");
        return 1;
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting socket option\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port_start);

    if (inet_pton(AF_INET, ip, &server.sin_addr) <= 0) {
        printf("Invalid IP Address\n");
        return 1;
    }

    printf("Scanning ports from %d to %d...\n", port_start, port_end);

    for (port = port_start; port <= port_end; port++) {
        server.sin_port = htons(port);

        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
            printf("Port %d is open\n", port);
        } else {
            printf("Port %d is closed\n", port);
        }
    }

    close(sock);
    return 0;
}