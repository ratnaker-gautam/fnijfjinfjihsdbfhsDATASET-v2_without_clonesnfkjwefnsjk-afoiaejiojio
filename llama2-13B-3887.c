//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct hostent *gethostbyname(const char *name);

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(80),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    memset(buffer, 0, 1024);

    printf("Scanning for open ports...\n");

    for (int i = 1; i <= PORT_RANGE; i++) {
        struct sockaddr_in client_addr = {
            .sin_family = AF_INET,
            .sin_port = htons(i),
            .sin_addr.s_addr = INADDR_ANY
        };

        socklen_t client_len = sizeof(client_addr);

        if (bind(sock, (struct sockaddr *)&client_addr, client_len) < 0) {
            perror("binding failed");
            continue;
        }

        if (listen(sock, 1) < 0) {
            perror("listening failed");
            continue;
        }

        printf("Listening on port %d...\n", i);

        int client_sock = accept(sock, NULL, NULL);

        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        char *host = gethostbyaddr((void *)&client_addr.sin_addr,
                                    client_addr.sin_family,
                                    sizeof(client_addr.sin_addr));

        if (host == NULL) {
            perror("gethostbyaddr failed");
            continue;
        }

        printf("Connection from %s on port %d\n", host, i);

        while (1) {
            recv(client_sock, buffer, 1024, 0);
            printf("Received message from %s: %s\n", host, buffer);

            send(client_sock, "Hello, world!", 13, 0);
        }
    }

    close(sock);

    return 0;
}