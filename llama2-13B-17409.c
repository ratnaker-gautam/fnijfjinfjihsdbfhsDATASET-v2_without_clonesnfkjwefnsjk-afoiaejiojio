//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 3);

    printf("Listening on port %d...\n", PORT);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);

        // Check if the client is trying to connect on port 8080
        if (strcmp(buffer, "HELLO") != 0) {
            send(client_sock, "REJECTED", 8, 0);
            close(client_sock);
            continue;
        }

        // Allow the client to connect
        send(client_sock, "CONNECTED", 8, 0);

        // Handle the client connection here...
    }

    close(sock);
    return 0;
}