//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_line[MAX_LINE], recv_line[MAX_LINE];
    int n;

    if (argc!= 3) {
        printf("Usage: %s <server_ip> <port>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(send_line, MAX_LINE, stdin);
        send(sockfd, send_line, strlen(send_line), 0);

        memset(recv_line, 0, MAX_LINE);
        n = recv(sockfd, recv_line, MAX_LINE, 0);
        if (n <= 0) {
            printf("Disconnected from server\n");
            break;
        }
        printf("Received: %s", recv_line);
    }

    close(sockfd);
    return 0;
}