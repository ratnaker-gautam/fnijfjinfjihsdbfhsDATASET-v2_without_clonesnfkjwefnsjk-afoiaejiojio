//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 65535
#define PORT "8080"
#define IP "127.0.0.1"

void print_packet(const char* packet, int length) {
    int i;
    for (i = 0; i < length; i++) {
        printf("%02X ", (unsigned char)packet[i]);
    }
    printf("\n");
}

int main() {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t addr_size;
    int client_len;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    inet_pton(AF_INET, IP, &server_addr.sin_addr);

    if (bind(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        addr_size = sizeof(client_addr);
        client_sock = accept(sock, (struct sockaddr*)&client_addr, &addr_size);
        if (client_sock == -1) {
            perror("accept");
            exit(1);
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            client_len = recv(client_sock, buffer, BUFFER_SIZE, 0);
            if (client_len <= 0) {
                break;
            }

            print_packet(buffer, client_len);

            send(client_sock, buffer, client_len, 0);
        }

        close(client_sock);
    }

    close(sock);
    return 0;
}