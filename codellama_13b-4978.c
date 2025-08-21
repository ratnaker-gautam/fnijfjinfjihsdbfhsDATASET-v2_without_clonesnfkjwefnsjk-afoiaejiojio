//Code Llama-13B DATASET v1.0 Category: Building a FTP Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define BUF_SIZE 1024

void send_command(int sock, char *cmd) {
    send(sock, cmd, strlen(cmd), 0);
    printf("Sent: %s\n", cmd);
}

void recv_response(int sock, char *buf) {
    int n = recv(sock, buf, BUF_SIZE, 0);
    printf("Received: %s\n", buf);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("192.168.1.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    char buf[BUF_SIZE] = {0};
    send_command(sock, "USER my_username");
    send_command(sock, "PASS my_password");
    send_command(sock, "PWD");
    send_command(sock, "CWD /");
    send_command(sock, "TYPE I");
    send_command(sock, "RETR my_file.txt");
    send_command(sock, "QUIT");

    while (1) {
        recv_response(sock, buf);
        if (strncmp(buf, "221", 3) == 0) {
            break;
        }
    }

    close(sock);
    return 0;
}