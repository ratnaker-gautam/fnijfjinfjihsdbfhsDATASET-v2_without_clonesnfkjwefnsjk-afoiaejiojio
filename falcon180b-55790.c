//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <signal.h>

#define SERVER "127.0.0.1"
#define PORT 25
#define BUF_SIZE 1024

void sig_handler(int signum) {
    if (signum == SIGINT) {
        printf("Interrupted by user\n");
        exit(0);
    }
}

void send_message(int sock) {
    char message[] = "Subject: Test Message\r\n\r\nHello, World!\r\n";
    send(sock, message, strlen(message), 0);
}

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    signal(SIGINT, sig_handler);

    send_message(sock);

    close(sock);

    return 0;
}