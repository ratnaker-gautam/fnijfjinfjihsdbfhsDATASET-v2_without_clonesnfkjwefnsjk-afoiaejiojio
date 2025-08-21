//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define MAX_PACKET_SIZE 1500
#define MAX_SOCKETS 10

void send_packet(int sock, char *msg) {
    int len = strlen(msg);
    send(sock, msg, len, 0);
}

int recv_packet(int sock, char *buf, int len) {
    int bytes_read = recv(sock, buf, len, 0);
    if (bytes_read <= 0) {
        return -1;
    }
    return bytes_read;
}

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char recvbuf[MAX_PACKET_SIZE];
    char sendbuf[MAX_PACKET_SIZE];
    int i;
    int count = 0;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("ERROR, could not resolve hostname");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    for (i = 0; i < MAX_SOCKETS; i++) {
        sprintf(sendbuf, "GET / HTTP/1.1\r\nHost: localhost\r\n\r\n");
        send_packet(sockfd, sendbuf);

        printf("Sent: %s\n", sendbuf);
        printf("Waiting for response...\n");

        memset(recvbuf, 0, sizeof(recvbuf));
        n = recv_packet(sockfd, recvbuf, sizeof(recvbuf));

        if (n > 0) {
            printf("Received: %s\n", recvbuf);
            printf("Response Code: %d\n", n);
            count++;
        }
    }

    printf("Total requests: %d\n", count);

    close(sockfd);
    return 0;
}