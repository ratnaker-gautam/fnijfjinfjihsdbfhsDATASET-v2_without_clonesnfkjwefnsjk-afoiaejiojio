//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT 8080

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 1) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        getpeername(client_sock, (struct sockaddr *)&client_addr, &client_len);

        if (client_addr.sin_port != htons(PORT)) {
            printf("Blocking incoming traffic from %s:%d...\n",
                   inet_ntoa(client_addr.sin_addr), client_addr.sin_port);
            continue;
        }

        printf("Allowing outgoing traffic to %s:%d...\n",
               inet_ntoa(client_addr.sin_addr), client_addr.sin_port);
        // do something with the client_sock
    }

    close(sock);
    return 0;
}