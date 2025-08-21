//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void send_error(int sockfd, const char *msg) {
    int n = send(sockfd, msg, strlen(msg), 0);
    if (n < 0) {
        perror("send error");
    }
}

void handle_client(int sockfd) {
    char buf[1024];
    while (1) {
        int n = recv(sockfd, buf, sizeof(buf), 0);
        if (n <= 0) {
            break;
        }
        printf("Received: %s\n", buf);
        send_error(sockfd, "404 Not Found");
    }
    close(sockfd);
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket error");
        return 1;
    }

    struct sockaddr_in serv_addr;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    int opt = 1;
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind error");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen error");
        return 1;
    }

    while (1) {
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("accept error");
            return 1;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork error");
            return 1;
        }
        if (pid == 0) {
            handle_client(newsockfd);
            exit(0);
        }
    }

    close(sockfd);
    return 0;
}