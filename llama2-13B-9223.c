//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, 3);

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);

        if (strcmp(buffer, "PEACE") == 0) {
            printf("PEACE received from %s\n", inet_ntoa(server_addr.sin_addr));
            shutdown(client_sock, SHUT_RD);
            close(client_sock);
        } else {
            printf("Invalid message received from %s\n", inet_ntoa(server_addr.sin_addr));
            close(client_sock);
        }
    }

    return 0;
}