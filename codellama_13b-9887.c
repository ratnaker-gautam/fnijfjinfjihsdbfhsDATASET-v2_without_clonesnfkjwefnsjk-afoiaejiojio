//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main(void) {
    int sock, n;
    char buf[MAX_BUF_SIZE];
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    socklen_t cli_addr_len;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen");
        exit(1);
    }

    cli_addr_len = sizeof(cli_addr);
    n = accept(sock, (struct sockaddr *) &cli_addr, &cli_addr_len);
    if (n < 0) {
        perror("accept");
        exit(1);
    }

    while (1) {
        bzero(buf, MAX_BUF_SIZE);
        n = read(n, buf, MAX_BUF_SIZE);
        if (n < 0) {
            perror("read");
            exit(1);
        }
        printf("Received from client: %s\n", buf);
        if (strncmp(buf, "exit", 4) == 0) {
            printf("Client disconnected\n");
            close(n);
            break;
        }
        printf("Sending response to client\n");
        n = write(n, "Server response\n", 14);
        if (n < 0) {
            perror("write");
            exit(1);
        }
    }

    close(sock);
    return 0;
}