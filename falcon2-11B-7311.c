//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: lively
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char response[100];
    int response_len;
    char hostname[100];
    int host_len;

    if(argc!= 2) {
        printf("Usage: %s hostname\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        printf("Error opening socket");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);
    serv_addr.sin_port = htons(0);

    if(connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server");
        return 1;
    }

    if(send(sockfd, "GET / HTTP/1.1\r\n", 30, 0) < 0) {
        printf("Error sending request");
        return 1;
    }

    if(recv(sockfd, response, sizeof(response), 0) < 0) {
        printf("Error receiving response");
        return 1;
    }

    printf("Response: %s\n", response);
    return 0;
}