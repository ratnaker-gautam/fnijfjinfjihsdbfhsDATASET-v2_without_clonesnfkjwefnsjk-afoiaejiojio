//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_LINE 1024
#define PORT 8000
#define ADDR "127.0.0.1"

int main() {
    int sock, new_sock, valread;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
    char buffer[MAX_LINE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("Socket creation failed");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ADDR);
    serv_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("Listen failed");
        exit(1);
    }

    new_sock = accept(sock, (struct sockaddr *)&cli_addr, &cli_len);
    if (new_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    valread = read(new_sock, buffer, MAX_LINE);
    if (valread == 0) {
        perror("Nothing read from client");
        exit(1);
    }

    printf("Client message: %s", buffer);

    if (strcmp(buffer, "I love you") == 0) {
        printf("Client said I love you\n");
        write(new_sock, "I love you too", 12);
    }
    else {
        printf("Client didn't say I love you\n");
        write(new_sock, "Get out of here", 12);
    }

    close(new_sock);
    close(sock);

    return 0;
}