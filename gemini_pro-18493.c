//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: careful
/* C IMAP Client */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char *server = "imap.example.com";
    char *username = "user";
    char *password = "pass";
    char buf[1024];

    /* Create a socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    /* Set up the server address */
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(993);
    if (inet_pton(AF_INET, server, &servaddr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    /* Connect to the server */
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return 1;
    }

    /* Login to the server */
    sprintf(buf, "A0 CAPABILITY\r\n");
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    sprintf(buf, "A1 LOGIN %s %s\r\n", username, password);
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    /* List the mailboxes */
    sprintf(buf, "A2 LIST \"\" *\r\n");
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    /* Logout of the server */
    sprintf(buf, "A3 LOGOUT\r\n");
    send(sockfd, buf, strlen(buf), 0);
    recv(sockfd, buf, sizeof(buf), 0);
    printf("%s", buf);

    /* Close the socket */
    close(sockfd);

    return 0;
}