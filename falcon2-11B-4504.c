//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT 21
#define MAXLINE 128

int main() {
    int sockfd, n;
    struct sockaddr_in serveraddr;
    char buffer[MAXLINE], buffer1[MAXLINE], command[MAXLINE], file[MAXLINE];
    char password[MAXLINE];

    /* create a socket */
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset((char *) &serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    if ((getsockname(sockfd, (struct sockaddr *) &serveraddr, (socklen_t*) &n)) < 0) {
        perror("getsockname failed");
        exit(EXIT_FAILURE);
    }

    /* connect to the server */
    if (connect(sockfd, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Username: ");
    fgets(buffer, MAXLINE, stdin);

    printf("Password: ");
    fgets(password, MAXLINE, stdin);

    printf("Connected to %s\n", inet_ntoa(serveraddr.sin_addr));

    /* send username and password to server */
    sprintf(command, "USER %s", buffer);
    send(sockfd, command, strlen(command), 0);
    printf("Sent: %s\n", command);

    sprintf(command, "PASS %s", password);
    send(sockfd, command, strlen(command), 0);
    printf("Sent: %s\n", command);

    printf("Welcome, %s!\n", buffer);

    /* send a LIST command to get a directory listing */
    sprintf(command, "LIST\r\n");
    send(sockfd, command, strlen(command), 0);
    printf("Sent: %s\n", command);

    while ((n = recv(sockfd, buffer, MAXLINE, 0)) > 0) {
        printf("%s", buffer);
        if (strstr(buffer, "227")!= NULL) {
            break;
        }
    }

    /* close socket */
    close(sockfd);

    return 0;
}