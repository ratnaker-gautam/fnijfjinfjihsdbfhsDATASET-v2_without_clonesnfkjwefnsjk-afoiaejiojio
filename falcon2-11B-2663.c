//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: rigorous
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1000];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(1234);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    listen(sockfd, 3);
    printf("Server is listening for incoming connections...\n");

    while(1) {
        sockfd = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t*)&n);
        if (sockfd < 0) {
            perror("accept failed");
            return 1;
        }

        printf("Got a connection from %s \n", inet_ntoa(serv_addr.sin_addr));

        if (read(sockfd, buffer, 1000) < 0) {
            perror("reading data failed");
            return 1;
        }

        printf("Message from the client: %s\n", buffer);

        write(sockfd, buffer, 1000);
        printf("Message sent to the client: %s\n", buffer);

        close(sockfd);
    }

    return 0;
}