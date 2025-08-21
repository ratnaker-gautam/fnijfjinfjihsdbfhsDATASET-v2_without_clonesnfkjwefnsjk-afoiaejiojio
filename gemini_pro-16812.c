//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

char *smtp_commands[] = {
    "HELO smtp.example.com",
    "MAIL FROM: <sender@example.com>",
    "RCPT TO: <recipient@example.com>",
    "DATA",
    "Subject: Thank you for your guidance\n",
    "Dear [Recipient Name],\n\n\
         I am writing to express my sincere gratitude for your guidance and support over the past few months. Your mentorship has been invaluable to me, and I am so grateful for your time and expertise.\n\n\
         I have learned so much from you, both professionally and personally. Your insights have helped me to grow both as a developer and as a person. I am truly honored to have had the opportunity to work with you.\n\n\
         I am now well-equipped to embark on my new journey, and I know that I will continue to benefit from the lessons you have taught me. Thank you again for everything.\n\n\
         Sincerely,\n\
         [Your Name]",
    ".",
    "QUIT"
};

int main(int argc, char *argv[]) {
    int sockfd, ret;
    struct sockaddr_in addr;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <recipient name> <recipient email>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr("smtp.example.com");

    ret = connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        perror("connect");
        exit(1);
    }

    char buf[1024];
    for (int i = 0; i < sizeof(smtp_commands) / sizeof(char *); i++) {
        strcpy(buf, smtp_commands[i]);
        strcat(buf, "\r\n");
        ret = send(sockfd, buf, strlen(buf), 0);
        if (ret < 0) {
            perror("send");
            exit(1);
        }

        memset(buf, 0, sizeof(buf));
        ret = recv(sockfd, buf, sizeof(buf), 0);
        if (ret < 0) {
            perror("recv");
            exit(1);
        }

        printf("%s", buf);
    }

    close(sockfd);
    return 0;
}