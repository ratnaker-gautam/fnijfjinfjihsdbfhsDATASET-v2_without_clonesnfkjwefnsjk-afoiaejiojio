//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    // Step 1: Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(1);
    }

    // Step 2: Connect to the FTP server
    struct sockaddr_in serveraddr;
    memset(&serveraddr, 0, sizeof(serveraddr));
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(21);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int connfd = connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
    if (connfd == -1) {
        perror("connect");
        exit(1);
    }

    // Step 3: Send the USER command
    char buf[1024];
    sprintf(buf, "USER anonymous\r\n");
    write(connfd, buf, strlen(buf));

    // Step 4: Read the server's response
    memset(buf, 0, sizeof(buf));
    read(connfd, buf, sizeof(buf));
    printf("%s", buf);

    // Step 5: Send the PASS command
    sprintf(buf, "PASS password\r\n");
    write(connfd, buf, strlen(buf));

    // Step 6: Read the server's response
    memset(buf, 0, sizeof(buf));
    read(connfd, buf, sizeof(buf));
    printf("%s", buf);

    // Step 7: Send the LIST command
    sprintf(buf, "LIST\r\n");
    write(connfd, buf, strlen(buf));

    // Step 8: Read the server's response
    memset(buf, 0, sizeof(buf));
    while (read(connfd, buf, sizeof(buf)) > 0) {
        printf("%s", buf);
    }

    // Step 9: Close the connection
    close(connfd);
    close(sockfd);

    return 0;
}