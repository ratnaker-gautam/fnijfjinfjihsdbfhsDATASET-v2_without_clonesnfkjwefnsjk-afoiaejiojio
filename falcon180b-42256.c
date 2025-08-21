//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_HOSTS 50
#define MAX_PORT_SIZE 6

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <IP address or hostname>\n", argv[0]);
        return 1;
    }

    char *ip = argv[1];
    struct hostent *host;
    host = gethostbyname(ip);

    if (host == NULL) {
        printf("Invalid hostname or IP address\n");
        return 1;
    }

    printf("Scanning %s...\n", ip);
    scan_ports(host->h_addr_list[0], 1, 65535);

    return 0;
}

void scan_ports(char *ip, int start_port, int end_port) {
    int sock;
    struct sockaddr_in server;
    char *message = "Scanning port...\n";

    for (int port = start_port; port <= end_port; port++) {
        memset(&server, 0, sizeof(server));
        server.sin_family = AF_INET;
        server.sin_port = htons(port);
        server.sin_addr.s_addr = inet_addr(ip);

        sock = socket(AF_INET, SOCK_STREAM, 0);

        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
            printf("Port %d is open\n", port);
        } else {
            printf("Port %d is closed\n", port);
        }

        close(sock);
    }
}