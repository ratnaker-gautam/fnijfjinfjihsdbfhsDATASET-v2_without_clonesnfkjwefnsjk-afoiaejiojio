//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_DATA 1024
#define PORT "3490"
#define INTERFACE "wlan0"

int main(int argc, char *argv[]) {
    int sockfd;
    int opt = 1;
    struct sockaddr_in server_addr;
    struct hostent *host;
    char buffer[MAX_DATA];
    char *ip_addr = "127.0.0.1";
    int len = strlen(ip_addr);
    int ret;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    server_addr.sin_addr.s_addr = inet_addr(ip_addr);

    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        fgets(buffer, MAX_DATA, stdin);
        send(sockfd, buffer, strlen(buffer), 0);

        memset(buffer, 0, MAX_DATA);
        ret = recv(sockfd, buffer, MAX_DATA, 0);
        if (ret <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}