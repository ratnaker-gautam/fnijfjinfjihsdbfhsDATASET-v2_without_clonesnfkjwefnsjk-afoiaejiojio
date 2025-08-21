//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port, i;
    struct sockaddr_in server;
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <ip_address>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(argv[1]);
    server.sin_port = htons(0);

    for (port = 1; port < PORT_RANGE; port++) {
        server.sin_port = htons(port);
        if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == 0) {
            break;
        }
    }

    if (server.sin_port == 0) {
        printf("No open ports found on %s\n", argv[1]);
        exit(0);
    }

    printf("Port %d is open on %s\n", server.sin_port, argv[1]);

    while (1) {
        recv(sock, buffer, 1024, 0);
        printf("Received data: %s\n", buffer);

        send(sock, "Ack", 3, 0);
    }

    close(sock);
    return 0;
}