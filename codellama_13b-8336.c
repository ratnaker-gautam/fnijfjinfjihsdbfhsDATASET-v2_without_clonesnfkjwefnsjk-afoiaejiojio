//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, new_sock, n, pid, len;
    char buffer[BUF_SIZE];
    struct sockaddr_in server_addr, client_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    len = sizeof(client_addr);
    new_sock = accept(sock, (struct sockaddr *)&client_addr, &len);
    if (new_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    pid = fork();
    if (pid < 0) {
        perror("fork failed");
        exit(1);
    }

    if (pid == 0) {
        close(sock);
        while (1) {
            n = read(new_sock, buffer, BUF_SIZE);
            if (n < 0) {
                perror("read failed");
                exit(1);
            }
            printf("Received message: %s\n", buffer);
            n = write(new_sock, buffer, BUF_SIZE);
            if (n < 0) {
                perror("write failed");
                exit(1);
            }
        }
        close(new_sock);
        exit(0);
    } else {
        close(new_sock);
        while (1) {
            printf("Enter message: ");
            fgets(buffer, BUF_SIZE, stdin);
            n = write(sock, buffer, BUF_SIZE);
            if (n < 0) {
                perror("write failed");
                exit(1);
            }
            n = read(sock, buffer, BUF_SIZE);
            if (n < 0) {
                perror("read failed");
                exit(1);
            }
            printf("Received message: %s\n", buffer);
        }
        close(sock);
        exit(0);
    }

    return 0;
}