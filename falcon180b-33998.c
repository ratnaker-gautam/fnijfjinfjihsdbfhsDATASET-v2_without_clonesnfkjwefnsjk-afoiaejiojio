//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define MAX_DATA_LEN 1024
#define SERVER_IP "speedtest.net"
#define SERVER_PORT 8080

void error_handling(const char* message);

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        error_handling("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr))!= 0) {
        error_handling("connect failed");
        close(sock);
        return 1;
    }

    char send_data[MAX_DATA_LEN] = "GET /speedtest HTTP/1.1\r\nHost: speedtest.net\r\nConnection: close\r\n\r\n";
    send(sock, send_data, strlen(send_data), 0);

    char recv_data[MAX_DATA_LEN];
    memset(recv_data, 0, sizeof(recv_data));
    recv(sock, recv_data, sizeof(recv_data), 0);

    printf("Received data: %s\n", recv_data);

    close(sock);
    return 0;
}

void error_handling(const char* message) {
    perror(message);
    exit(1);
}