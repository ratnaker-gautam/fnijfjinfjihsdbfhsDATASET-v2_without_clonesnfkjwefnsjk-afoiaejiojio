//GEMINI-pro DATASET v1.0 Category: Building a POP3 Client ; Style: active
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define POP3_PORT 110
#define BUF_SIZE 1024

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <server> <username> <password>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *server = argv[1];
    char *username = argv[2];
    char *password = argv[3];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(POP3_PORT);
    addr.sin_addr.s_addr = inet_addr(server);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buf[BUF_SIZE];
    read(sockfd, buf, BUF_SIZE);
    printf("%s", buf);

    // Send the USER command
    snprintf(buf, BUF_SIZE, "USER %s\r\n", username);
    write(sockfd, buf, strlen(buf));
    read(sockfd, buf, BUF_SIZE);
    printf("%s", buf);

    // Send the PASS command
    snprintf(buf, BUF_SIZE, "PASS %s\r\n", password);
    write(sockfd, buf, strlen(buf));
    read(sockfd, buf, BUF_SIZE);
    printf("%s", buf);

    // Send the STAT command
    write(sockfd, "STAT\r\n", strlen("STAT\r\n"));
    read(sockfd, buf, BUF_SIZE);
    printf("%s", buf);

    // Send the LIST command
    write(sockfd, "LIST\r\n", strlen("LIST\r\n"));
    int num_messages = 0;
    while (read(sockfd, buf, BUF_SIZE) != 0) {
        if (strncmp(buf, ".", 1) == 0) {
            break;
        }
        printf("%s", buf);
        num_messages++;
    }

    // Send the RETR command
    snprintf(buf, BUF_SIZE, "RETR %d\r\n", 1);
    write(sockfd, buf, strlen(buf));
    read(sockfd, buf, BUF_SIZE);
    printf("%s", buf);

    // Send the QUIT command
    write(sockfd, "QUIT\r\n", strlen("QUIT\r\n"));
    read(sockfd, buf, BUF_SIZE);
    printf("%s", buf);

    close(sockfd);

    return EXIT_SUCCESS;
}