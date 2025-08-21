//Falcon-180B DATASET v1.0 Category: Firewall ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(12345);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Firewall is running...\n");

    while (1) {
        addrlen = sizeof(client_addr);
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &addrlen);

        if (client_sock == -1) {
            perror("accept");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            ssize_t recv_len = recv(client_sock, buffer, BUFFER_SIZE, 0);

            if (recv_len <= 0) {
                break;
            }

            char *request = strstr(buffer, "GET");

            if (request == NULL) {
                send(client_sock, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n", 71, 0);
            } else {
                send(client_sock, "HTTP/1.1 200 OK\r\nContent-Length: 0\r\n\r\n", 61, 0);
            }
        }

        close(client_sock);
    }

    close(sock);

    return 0;
}