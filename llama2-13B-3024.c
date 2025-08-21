//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_PACKET_SIZE 1024

struct client_info {
    int sock;
    char client_ip[16];
    char client_port[6];
};

int main() {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    if (listen(listen_sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("Listening failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);

        if (client_sock < 0) {
            perror("Accept failed");
            continue;
        }

        char client_ip[16];
        char client_port[6];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
        sprintf(client_port, "%d", ntohs(client_addr.sin_port));

        printf("New client connection from %s:%s\n", client_ip, client_port);

        // Handle client requests here...

        close(client_sock);
    }

    return 0;
}