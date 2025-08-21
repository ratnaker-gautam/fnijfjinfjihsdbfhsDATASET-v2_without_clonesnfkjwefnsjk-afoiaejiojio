//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <URL>\n", argv[0]);
        return 1;
    }

    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80); // HTTP port
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]); // URL

    int status = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    if (status < 0) {
        perror("ERROR connecting");
        return 1;
    }

    char buffer[1024];
    int n;

    while (1) {
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("ERROR reading from socket");
            return 1;
        }

        if (buffer[0] == '\r' && buffer[1] == '\n') {
            printf("Website is up\n");
            break;
        }

        sleep(1);
    }

    close(sockfd);
    return 0;
}