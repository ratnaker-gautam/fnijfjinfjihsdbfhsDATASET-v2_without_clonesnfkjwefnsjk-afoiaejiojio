//MISTRAL-7B DATASET v1.0 Category: Firewall ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define PORT 8080
#define MAXLINE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAXLINE];
    time_t curr_time;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    printf("Firewall program started on port %d\n", PORT);

    while(1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        time(&curr_time);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&curr_time));
        printf("Connection accepted at %s\n", buffer);

        read(newsockfd, buffer, MAXLINE);
        printf("Received message: %s\n", buffer);

        if(strstr(buffer, "attack") != NULL) {
            close(newsockfd);
            printf("Denying access from %s:%d due to suspicious activity\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
            continue;
        }

        write(newsockfd, "Hello, you are allowed to access this system\n", strlen("Hello, you are allowed to access this system\n"));
        close(newsockfd);

        time(&curr_time);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&curr_time));
        printf("Connection closed at %s\n", buffer);
    }

    close(sockfd);
    return 0;
}