//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

struct connection {
    int sock;
    struct sockaddr_in addr;
};

void init_ports(int *ports, int count) {
    int i;
    for (i = 0; i < count; i++) {
        ports[i] = htons(i + 1);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in own_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&own_addr, sizeof(own_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CONNECTIONS);

    int ports[PORT_RANGE];
    init_ports(ports, PORT_RANGE);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len);

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        struct connection *conn = malloc(sizeof(struct connection));
        conn->sock = client_sock;
        conn->addr = client_addr;

        // Add connection to list
        // ...

        // Process connection
        // ...

        // Close connection
        close(conn->sock);
        free(conn);
    }

    return 0;
}