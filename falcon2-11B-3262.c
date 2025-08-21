//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256],*message;
    int num_bytes_read;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    if ((portno = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t*)&serv_addr)) == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    printf("Connection established.\n");
    while ((num_bytes_read = recv(portno, buffer, 256, 0)) > 0) {
        printf("Received: %s\n", buffer);
        message = strstr(buffer, ".");
        if (message!= NULL) {
            printf("Received message: %s\n", message);
        }
    }

    close(portno);
    return 0;
}