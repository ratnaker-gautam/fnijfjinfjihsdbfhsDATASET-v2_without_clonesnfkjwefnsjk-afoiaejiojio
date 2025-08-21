//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 10
#define MAX_PACKET_SIZE 1024

struct connection {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[100];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    struct connection connections[MAX_CONNECTIONS];
    int num_connections = 0;

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        char client_name[100];
        getnameinfo((struct sockaddr *)&client_addr, client_len, client_name, 100, NULL, 0, NULL);

        if (strlen(client_name) > 0) {
            printf("New connection from %s\n", client_name);
        }

        connections[num_connections].sock = client_sock;
        connections[num_connections].client_addr = client_addr;
        strcpy(connections[num_connections].client_name, client_name);

        num_connections++;

        if (num_connections >= MAX_CONNECTIONS) {
            printf("Too many connections, dropping oldest\n");
            close(connections[0].sock);
            num_connections--;
        }
    }

    return 0;
}