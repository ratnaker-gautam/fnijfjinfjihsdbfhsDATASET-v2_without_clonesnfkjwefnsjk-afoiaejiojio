//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, valread, n, portno, clientlen;
    struct sockaddr_in serv_addr, client_addr;
    char buf[1024], *line = NULL, *p;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1000);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        clientlen = sizeof(client_addr);
        if ((n = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s port %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while ((valread = recv(n, buf, 1024, 0)) > 0) {
            printf("Received %s\n", buf);
            line = strtok(buf, "\n");
            while (line!= NULL) {
                printf("%s", line);
                line = strtok(NULL, "\n");
            }
            send(n, "OK\n", 4, 0);
        }

        close(n);
    }

    close(sockfd);
    return 0;
}