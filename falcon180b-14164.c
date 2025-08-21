//Falcon-180B DATASET v1.0 Category: Email Client ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 1000
#define PORT 8080

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen, i, n;
    char buffer[MAX];
    struct sockaddr_in serv_addr, cli_addr;
    time_t t;
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);
    puts("SERVER is listening");

    while (1)
    {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0)
            error("ERROR on accept");

        send(newsockfd, "SERVER: Juliet's Email Server\r\n", 30, 0);
        send(newsockfd, "Please enter your email address: ", 33, 0);
        bzero(buffer, MAX);
        n = read(newsockfd, buffer, MAX);
        if (n < 0)
            error("ERROR reading email address");
        buffer[n] = '\0';
        printf("Email address received: %s\n", buffer);

        fp = fopen("emails.txt", "a");
        fprintf(fp, "Email address: %s\n", buffer);
        fclose(fp);

        send(newsockfd, "Email address accepted.\r\n", 24, 0);
        send(newsockfd, "Enter your message: ", 19, 0);
        bzero(buffer, MAX);
        n = read(newsockfd, buffer, MAX);
        if (n < 0)
            error("ERROR reading message");
        buffer[n] = '\0';
        printf("Message received: %s\n", buffer);

        time(&t);
        fprintf(fp, "Message sent at %s", ctime(&t));
        fclose(fp);

        send(newsockfd, "Message sent.\r\n", 15, 0);
        close(newsockfd);
    }

    return 0;
}