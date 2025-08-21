//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define POP3_PORT 110

int main()
{
    int sockfd;
    struct sockaddr_in servaddr;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set up the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(POP3_PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
    {
        perror("connect");
        return EXIT_FAILURE;
    }

    // Receive the greeting message
    char buf[1024];
    int n;
    n = read(sockfd, buf, sizeof(buf));
    if (n == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the USER command
    char user[1024];
    printf("Enter your username: ");
    scanf("%s", user);
    sprintf(buf, "USER %s\r\n", user);
    n = write(sockfd, buf, strlen(buf));
    if (n == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the response to the USER command
    n = read(sockfd, buf, sizeof(buf));
    if (n == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the PASS command
    char pass[1024];
    printf("Enter your password: ");
    scanf("%s", pass);
    sprintf(buf, "PASS %s\r\n", pass);
    n = write(sockfd, buf, strlen(buf));
    if (n == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the response to the PASS command
    n = read(sockfd, buf, sizeof(buf));
    if (n == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }
    printf("%s", buf);

    // Send the LIST command
    sprintf(buf, "LIST\r\n");
    n = write(sockfd, buf, strlen(buf));
    if (n == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the response to the LIST command
    while ((n = read(sockfd, buf, sizeof(buf))) > 0)
    {
        printf("%s", buf);
    }
    if (n == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }

    // Send the RETR command
    char msg_num[1024];
    printf("Enter the message number you want to retrieve: ");
    scanf("%s", msg_num);
    sprintf(buf, "RETR %s\r\n", msg_num);
    n = write(sockfd, buf, strlen(buf));
    if (n == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Receive the response to the RETR command
    while ((n = read(sockfd, buf, sizeof(buf))) > 0)
    {
        printf("%s", buf);
    }
    if (n == -1)
    {
        perror("read");
        return EXIT_FAILURE;
    }

    // Send the QUIT command
    sprintf(buf, "QUIT\r\n");
    n = write(sockfd, buf, strlen(buf));
    if (n == -1)
    {
        perror("write");
        return EXIT_FAILURE;
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}