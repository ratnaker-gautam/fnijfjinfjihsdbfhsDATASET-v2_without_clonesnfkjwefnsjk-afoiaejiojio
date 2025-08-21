//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BACKLOG 5
#define BUFF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[])
{
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    int server_sock;
    if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) == 1) {
        if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            perror("bind");
            exit(EXIT_FAILURE);
        }

        if (listen(server_sock, BACKLOG) == -1) {
            perror("listen");
            exit(EXIT_FAILURE);
        }

        printf("Listening on %s:%d...\n", argv[1], PORT);

        while (1) {
            int client_sock = accept(server_sock, NULL, NULL);
            if (client_sock == -1) {
                perror("accept");
                continue;
            }

            char buffer[BUFF_SIZE];
            if (recv(client_sock, buffer, BUFF_SIZE, 0) == -1) {
                perror("recv");
                close(client_sock);
                continue;
            }

            printf("Received: %s\n", buffer);

            if (strstr(buffer, "firewall")!= NULL) {
                if (send(client_sock, "Firewall activated!", 19, 0) == -1) {
                    perror("send");
                    close(client_sock);
                    continue;
                }

                close(client_sock);
            }
        }
    }

    close(server_sock);
    return 0;
}