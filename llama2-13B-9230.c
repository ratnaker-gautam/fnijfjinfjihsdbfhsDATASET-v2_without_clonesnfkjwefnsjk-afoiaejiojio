//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80); // default port 80
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    int num_ports = 0;
    int port = 0;
    char *ip = inet_ntoa(server_addr.sin_addr);

    printf("Scanning ports on %s...\n", ip);

    for (port = 1; port < PORT_RANGE; port++) {
        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(port);
        client_addr.sin_addr = server_addr.sin_addr;

        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket() failed");
            continue;
        }

        connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));

        char buffer[256];
        recv(sock, buffer, 256, 0);

        if (strcmp(buffer, "Hello, client!") == 0) {
            num_ports++;
        }

        close(sock);
    }

    printf("Port %d is open\n", port);

    return 0;
}