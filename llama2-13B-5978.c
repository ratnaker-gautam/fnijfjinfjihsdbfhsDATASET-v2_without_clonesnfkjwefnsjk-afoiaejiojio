//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define PORT 80

struct client_info {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[50];
};

int main(int argc, char *argv[]) {
    int listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in listen_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    if (listen(listen_sock, 3) < 0) {
        perror("Listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(listen_sock, NULL, NULL);
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        if (getpeername(client_sock, (struct sockaddr *)&client_addr, &client_addr_len) < 0) {
            perror("Getpeername failed");
            close(client_sock);
            continue;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);

        if (strcmp(client_ip, "127.0.0.1") != 0) {
            printf("Blocking connection from %s\n", client_ip);
            close(client_sock);
        } else {
            printf("Allowing connection from %s\n", client_ip);
            struct client_info *client = malloc(sizeof(struct client_info));
            client->sock = client_sock;
            client->client_addr = client_addr;
            strcpy(client->client_name, "Localhost");
            printf("Client connected: %s\n", client->client_name);
        }
    }

    close(listen_sock);
    return 0;
}