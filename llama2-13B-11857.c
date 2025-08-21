//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CLIENT_CONNECTIONS 5
#define MAX_PACKET_SIZE 1024

struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
    char client_name[64];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    while (1) {
        struct client_info client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);
        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        getpeername(client_sock, (struct sockaddr *)&client.ip_addr, (socklen_t*)&client_len);
        printf("New client connection from IP: %s\n", client.ip_addr);

        char packet[MAX_PACKET_SIZE];
        int bytes_read = read(client_sock, packet, MAX_PACKET_SIZE);
        if (bytes_read < 0) {
            perror("Read failed");
            close(client_sock);
            continue;
        }

        packet[bytes_read] = 0;
        printf("Received packet: %s\n", packet);

        // Do something with the packet
        // ...

        close(client_sock);
    }

    return 0;
}