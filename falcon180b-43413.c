//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <math.h>

#define MAX 65535
#define LISTEN_PORT 8080

int main() {
    int sock, newsock, portno, clilen, i, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1025];
    int flag = 0;
    int count = 0;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    puts("Port Scanner");

    for (portno = 1; portno <= MAX; portno++) {
        if ((connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr))) == 0) {
            flag = 1;
            break;
        }
    }

    if (flag == 0) {
        printf("\nConnection Failed\n");
        exit(1);
    }

    printf("\nConnected to %s on Port %d\n", inet_ntoa(serv_addr.sin_addr), ntohs(serv_addr.sin_port));

    while (1) {
        listen(sock, 5);
        clilen = sizeof(cli_addr);
        newsock = accept(sock, (struct sockaddr *)&cli_addr, &clilen);

        if (newsock < 0) {
            perror("accept");
            exit(1);
        }

        printf("\nConnection from %s on Port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buffer, 1025);
            valread = read(newsock, buffer, 1024);

            if (valread <= 0) {
                if (valread == 0)
                    printf("\nConnection closed by %s\n", inet_ntoa(cli_addr.sin_addr));
                else
                    perror("read");

                close(newsock);
                break;
            }

            buffer[valread] = '\0';
            printf("%s", buffer);
        }
    }

    close(sock);
    return 0;
}