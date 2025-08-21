//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_START 1
#define PORT_END 65535
#define BUFFER_SIZE 1024

int main() {
    int sockfd, i, port;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];
    char *ip = "127.0.0.1"; // Change this to scan another IP

    printf("\n*********************************************************************************\n");
    printf("*                                                                               *\n");
    printf("*                    ***** WELCOME TO THE PORT SCANNER *****                    *\n");
    printf("*                                                                               *\n");
    printf("*                                                                               *\n");
    printf("*********************************************************************************\n");

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR: Could not create socket\n");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);

    for (port = PORT_START; port <= PORT_END; port++) {
        serv_addr.sin_port = htons(port);

        if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            continue;
        }

        memset(buffer, '\0', BUFFER_SIZE);

        send(sockfd, "SYN", 2, 0);

        int received = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (received > 0 && strstr(buffer, "SYN") != NULL) {
            printf("PORT %d OPEN\n", port);
        }

        close(sockfd);
    }

    printf("\nScan completed! Press any key to exit...\n");
    getchar();
    close(sockfd);
    return 0;
}