//Falcon-180B DATASET v1.0 Category: Network Ping Test ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define TRUE 1
#define FALSE 0
#define PORT 80
#define MAX 100

void ping(char *ip);

int main(int argc, char *argv[]) {
    if(argc < 2){
        printf("Usage:./ping_test <IP Address>\n");
        exit(1);
    }

    char *ip = argv[1];
    ping(ip);

    return 0;
}

void ping(char *ip) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_data[MAX];
    char recv_data[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if(sockfd < 0){
        printf("Error : Could not create socket \n");
        exit(0);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, ip, &serv_addr.sin_addr);

    if(connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0){
        printf("Error : Could not connect to server \n");
        exit(0);
    }

    printf("Connected to %s\n", ip);

    while(TRUE){
        memset(send_data, 0, sizeof(send_data));
        memset(recv_data, 0, sizeof(recv_data));

        sprintf(send_data, "GET / HTTP/1.0\r\n\r\n");

        n = send(sockfd, send_data, strlen(send_data), 0);

        if(n < 0){
            printf("Error : Could not send data \n");
            exit(0);
        }

        n = recv(sockfd, recv_data, sizeof(recv_data), 0);

        if(n < 0){
            printf("Error : Could not receive data \n");
            exit(0);
        }

        printf("Received Data : %s\n", recv_data);

        if(strstr(recv_data, "200 OK") == NULL){
            printf("Server not responding\n");
            exit(0);
        }
    }

    close(sockfd);
}