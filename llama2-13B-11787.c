//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/telnet.h>

#define PORT_RANGE 1024

int main(int argc, char *argv[]) {
    int sock = 0, port = 0;
    struct sockaddr_in server_addr;
    char buffer[256];

    if (argc < 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_RANGE);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Connected to %s\n", inet_ntoa(server_addr.sin_addr));

    while (1) {
        recv(sock, buffer, 256, 0);
        printf("Received: %s\n", buffer);

        if (strstr(buffer, "0123456789") != NULL) {
            port = atoi(strstr(buffer, "0123456789"));
            break;
        }
    }

    send(sock, "Hello, my dear port!", 24, 0);

    close(sock);

    return 0;
}