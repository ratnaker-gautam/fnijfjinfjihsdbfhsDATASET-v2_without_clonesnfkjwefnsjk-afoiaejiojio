//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PACKET_SIZE 1500

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(8080);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Internet Speed Test\n");
    printf("Please wait while the test runs...\n");

    char packet[MAX_PACKET_SIZE];
    bzero(packet, MAX_PACKET_SIZE);
    bzero(&serv_addr, sizeof(serv_addr));

    for (int i = 0; i < 100; i++) {
        memset(packet, 'A', MAX_PACKET_SIZE);
        send(sockfd, packet, MAX_PACKET_SIZE, 0);
        n = recv(sockfd, packet, MAX_PACKET_SIZE, 0);
        printf("%s\n", packet);
    }

    printf("Test Complete!\n");

    close(sockfd);
    return 0;
}