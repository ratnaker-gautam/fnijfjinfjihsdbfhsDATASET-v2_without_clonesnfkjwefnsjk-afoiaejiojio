//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <sys/types.h>

#define MAX 10

struct sockaddr_in serv_addr;
int sockfd;
char sendData[1024];
char recvData[1024];
int recv_size;

void error(const char *msg) {
    perror(msg);
    exit(0);
}

void broadcast(int sockfd, char* message, int length) {
    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &opt, sizeof(opt));
    sendto(sockfd, message, length, 0, (struct sockaddr*)NULL, 0);
}

int main() {
    int opt = 1;
    int addrlen = sizeof(serv_addr);
    char* ip = "192.168.1.255";
    int port = 12345;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        error("socket failed");
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error("setsockopt");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(port);

    while (1) {
        if (recvfrom(sockfd, recvData, sizeof(recvData), 0, (struct sockaddr*)NULL, NULL) < 0) {
            error("recvfrom");
        }
        printf("Received message: %s\n", recvData);
    }

    close(sockfd);

    return 0;
}