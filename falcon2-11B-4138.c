//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int sockfd, portno, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(serv_addr);
    char buffer[1024];

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        printf("ERROR opening socket\n");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if ( bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0 ) {
        printf("ERROR on binding\n");
        exit(1);
    }

    if ( listen(sockfd, 3) < 0 ) {
        printf("ERROR on listen\n");
        exit(1);
    }

    if ( (newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0 ) {
        printf("ERROR on accept\n");
        exit(1);
    }

    printf("Got connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if ( read(newsockfd, buffer, sizeof(buffer)) < 0 ) {
            printf("ERROR on reading from client\n");
            exit(1);
        }
        printf("Client said: %s\n", buffer);
        memset(buffer, 0, sizeof(buffer));
        if ( write(newsockfd, "ACK!", sizeof("ACK!")) < 0 ) {
            printf("ERROR on writing to client\n");
            exit(1);
        }
    }

    return 0;
}