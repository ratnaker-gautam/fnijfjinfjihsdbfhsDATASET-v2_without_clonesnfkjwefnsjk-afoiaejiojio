//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 21

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;
    char recvline[1024];

    if (argc < 3) {
        printf("Usage: %s <server_ip> <filename>\n", argv[0]);
        return -1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) == -1) {
        perror("inet_pton");
        return -1;
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("connect");
        return -1;
    }

    char *user = "USER anonymous\r\n";
    char *pass = "PASS anonymous@example.com\r\n";
    char *retr = "RETR %s\r\n";
    char *quit = "QUIT\r\n";
    char buffer[1024];

    write(sockfd, user, strlen(user));
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);

    write(sockfd, pass, strlen(pass));
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);

    sprintf(buffer, retr, argv[2]);
    write(sockfd, buffer, strlen(buffer));
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);

    FILE *fp = fopen(argv[2], "w");
    while (read(sockfd, buffer, sizeof(buffer)) > 0) {
        fwrite(buffer, 1, sizeof(buffer), fp);
    }
    fclose(fp);

    write(sockfd, quit, strlen(quit));
    read(sockfd, buffer, sizeof(buffer));
    printf("%s", buffer);

    close(sockfd);

    return 0;
}