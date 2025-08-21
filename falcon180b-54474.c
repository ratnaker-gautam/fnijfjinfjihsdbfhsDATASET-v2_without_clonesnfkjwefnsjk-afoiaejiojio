//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define MAX_DATA 1024

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    char send_data[MAX_DATA];
    char recv_data[MAX_DATA];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8080);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {
        memset(send_data, 0, MAX_DATA);
        memset(recv_data, 0, MAX_DATA);

        sprintf(send_data, "GET / HTTP/1.1\r\nHost: 127.0.0.1:8080\r\nConnection: close\r\n\r\n");

        n = send(sock, send_data, strlen(send_data), 0);

        if (n < 0) {
            printf("Error sending data\n");
            exit(1);
        }

        n = recv(sock, recv_data, MAX_DATA, 0);

        if (n < 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s\n", recv_data);
    }

    close(sock);

    return 0;
}