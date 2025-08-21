//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock, port;
    struct sockaddr_in server_addr;
    char buffer[1024];

    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(0);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        close(sock);
        return 3;
    }

    printf("Connected to %s\n", argv[1]);

    for (port = 1; port <= PORT_RANGE; port++) {
        if (send(sock, "QUERY", 5, 0) < 0) {
            perror("send failed");
            close(sock);
            return 4;
        }

        recv(sock, buffer, 1024, 0);

        if (strstr(buffer, "open") != NULL) {
            printf("Port %d is open\n", ntohs(server_addr.sin_port));
        } else {
            printf("Port %d is closed\n", ntohs(server_addr.sin_port));
        }
    }

    close(sock);

    return 0;
}