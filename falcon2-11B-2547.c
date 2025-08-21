//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: romantic
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main()
{
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buf[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0)
    {
        perror("Error opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serv_addr.sin_port = htons(21);

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
    {
        perror("Error connecting");
        exit(1);
    }

    printf("FTP Client\n");
    printf("Username: ");
    fgets(buf, sizeof(buf), stdin);

    if (write(sockfd, buf, strlen(buf)) < 0)
    {
        perror("Error writing to socket");
        exit(1);
    }

    if (read(sockfd, buf, 256) < 0)
    {
        perror("Error reading from socket");
        exit(1);
    }

    printf("Welcome, %s\n", buf);

    printf("Enter the file name to upload: ");
    fgets(buf, sizeof(buf), stdin);

    if (write(sockfd, buf, strlen(buf)) < 0)
    {
        perror("Error writing to socket");
        exit(1);
    }

    if (read(sockfd, buf, 256) < 0)
    {
        perror("Error reading from socket");
        exit(1);
    }

    printf("File uploaded successfully: %s\n", buf);

    close(sockfd);
    return 0;
}