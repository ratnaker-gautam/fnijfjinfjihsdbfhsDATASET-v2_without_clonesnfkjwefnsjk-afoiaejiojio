//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>

#define BUFFER_SIZE 10
#define PORT_START 1
#define PORT_END 1024

int main(int argc, char *argv[]) {
    int sockfd, i, ret;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char msg[100];

    if (argc != 2) {
        printf("Usage: %s <target>\n", argv[0]);
        return 1;
    }

    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(0);
    inet_pton(AF_INET, argv[1], &serv_addr.sin_addr);

    for (i = PORT_START; i <= PORT_END; i++) {
        serv_addr.sin_port = htons(i);

        if (sendto(sockfd, "Yo Ho!", BUFFER_SIZE, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            perror("sendto failed");
            close(sockfd);
            return 1;
        }

        memset(buffer, 0, BUFFER_SIZE);
        ret = recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL);

        if (ret > 0) {
            snprintf(msg, sizeof(msg), "Port %d on %s is open,Arr matey!", i, argv[1]);
            printf("%s\n", msg);
        }
    }

    close(sockfd);
    return 0;
}