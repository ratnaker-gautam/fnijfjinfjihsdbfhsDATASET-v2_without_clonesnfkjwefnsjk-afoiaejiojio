//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: safe
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    fputs(message, stderr);
    fputs("\n", stderr);
    exit(1);
}

int main(int argc, char *argv[]) {
    int serv_sock, cli_sock, str_len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    if (argc != 2) {
        printf("Usage : %s <port>\n", argv[0]);
        exit(1);
    }

    serv_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (serv_sock == -1) {
        error_handling("Failed to open socket\n");
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    if (bind(serv_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        error_handling("Failed to bind\n");
    }

    if (listen(serv_sock, 5) == -1) {
        error_handling("Failed to listen\n");
    }

    printf("Listening on port %d\n", PORT);

    cli_sock = accept(serv_sock, (struct sockaddr *)&cli_addr, &str_len);
    if (cli_sock == -1) {
        error_handling("Failed to accept\n");
    }

    printf("Connected client: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        int read_size;

        read_size = recv(cli_sock, buffer, BUFFER_SIZE, 0);
        if (read_size == 0) {
            puts("Client disconnected");
            break;
        } else if (read_size < 0) {
            error_handling("Error during receiving data\n");
        }

        printf("Received packet size : %d\nReceived packet : %s\n", read_size, buffer);

        send(cli_sock, buffer, strlen(buffer), 0);
    }

    close(cli_sock);
    close(serv_sock);

    return 0;
}