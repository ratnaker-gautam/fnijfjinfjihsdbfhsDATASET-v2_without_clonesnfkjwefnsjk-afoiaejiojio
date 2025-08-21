//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE 1024
#define MAX_CLIENTS 5

struct client {
    int sock;
    char name[50];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(11000),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 5);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        char name[50];
        printf("Welcome, %s!", name);

        while (1) {
            char buffer[MAX_LINE];
            printf("> ");
            fgets(buffer, MAX_LINE, stdin);
            printf("You said: %s\n", buffer);

            if (strcmp(buffer, "quit") == 0) {
                break;
            }

            send(client_sock, buffer, strlen(buffer), 0);
        }

        close(client_sock);
    }

    return 0;
}