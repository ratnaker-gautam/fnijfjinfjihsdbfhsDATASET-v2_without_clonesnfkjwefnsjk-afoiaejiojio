//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define SERVER "speedtest.net"
#define PORT 80
#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];
    int bytes_sent, bytes_recv;
    double start_time, end_time;

    if (argc!= 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return 1;
    }

    FILE *fp = fopen(argv[1], "rb");
    if (fp == NULL) {
        printf("Error opening file\n");
        close(sock);
        return 1;
    }

    start_time = time(NULL);
    while (fread(send_buf, 1, BUF_SIZE, fp) > 0) {
        bytes_sent = send(sock, send_buf, strlen(send_buf), 0);
        if (bytes_sent <= 0) {
            printf("Error sending data\n");
            break;
        }
    }
    end_time = time(NULL);

    close(sock);
    fclose(fp);

    printf("Time taken: %lf seconds\n", difftime(end_time, start_time));
    printf("Bytes sent: %d\n", bytes_sent);

    return 0;
}