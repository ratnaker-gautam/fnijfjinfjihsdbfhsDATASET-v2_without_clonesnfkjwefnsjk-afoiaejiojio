//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUF_SIZE 1024

int main() {
    int sockfd, portno, n, len;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    portno = 8080;

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding to port\n");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, BUF_SIZE);
        len = recvfrom(sockfd, buffer, BUF_SIZE, 0, (struct sockaddr *)&cli_addr, &len);
        if (len < 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s\n", buffer);

        if (strcmp(buffer, "QoS_START") == 0) {
            printf("QoS monitoring started\n");
        } else if (strcmp(buffer, "QoS_STOP") == 0) {
            printf("QoS monitoring stopped\n");
        } else if (strcmp(buffer, "QoS_REPORT") == 0) {
            printf("QoS monitoring report requested\n");
        } else {
            printf("Invalid command received\n");
        }
    }

    return 0;
}