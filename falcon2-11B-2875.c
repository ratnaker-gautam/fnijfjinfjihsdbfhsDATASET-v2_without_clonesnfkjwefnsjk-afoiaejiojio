//Falcon2-11B DATASET v1.0 Category: Website Uptime Monitor ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    srand((unsigned)time(NULL));

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(rand() % 10000 + 1024);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    printf("Connected to server\n");
    sleep(2);

    printf("Requesting data\n");
    n = write(sockfd, "GET / HTTP/1.1\r\n\r\n", 37);
    if (n < 0) {
        perror("write failed");
        exit(1);
    }
    sleep(1);

    printf("Reading response\n");
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read failed");
        exit(1);
    }
    printf("Response: %s\n", buffer);

    close(sockfd);

    return 0;
}