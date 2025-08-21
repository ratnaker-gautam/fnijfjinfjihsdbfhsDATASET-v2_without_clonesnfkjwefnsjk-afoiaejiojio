//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, newsockfd, portno, clilen, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    long int bytes_sent = 0, bytes_received = 0;
    double start_time, end_time, total_time;
    double upload_speed, download_speed;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(SERVER_PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        return 1;
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    printf("Waiting for connection...\n");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        printf("Connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            n = read(newsockfd, buffer, BUFFER_SIZE);
            if (n <= 0) {
                printf("Connection closed by client\n");
                break;
            }

            bytes_received += n;
            total_time = difftime(time(NULL), start_time);
            if (total_time >= 1) {
                download_speed = (double)bytes_received / total_time;
                printf("Download speed: %.2f KB/s\n", download_speed);
                bytes_received = 0;
                start_time = time(NULL);
            }
        }

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}