//Falcon-180B DATASET v1.0 Category: Firewall ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 8080
#define IP "127.0.0.1"

int main() {
    int sock, client_sock;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];
    int addr_size;
    int port;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr(IP);

    bind(sock, (struct sockaddr *)&server, sizeof(server));

    while (1) {
        addr_size = sizeof(client);
        recvfrom(sock, buffer, BUFFER_SIZE, 0, (struct sockaddr *)&client, &addr_size);

        port = ntohs(client.sin_port);
        if (port == 80) {
            printf("Blocked HTTP traffic from %s:%d\n", inet_ntoa(client.sin_addr), port);
            continue;
        } else if (port == 443) {
            printf("Blocked HTTPS traffic from %s:%d\n", inet_ntoa(client.sin_addr), port);
            continue;
        } else {
            printf("Allowing traffic from %s:%d\n", inet_ntoa(client.sin_addr), port);
        }
    }

    close(sock);
    return 0;
}