//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define HOST "google.com"
#define PORT 80
#define TIMEOUT 5

int check_uptime(char *host, int port) {
    int sockfd, ret;
    struct sockaddr_in addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(host);

    ret = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));
    if (ret < 0) {
        perror("connect");
        close(sockfd);
        return -1;
    }
    close(sockfd);
    return 0;
}

int main(int argc, char **argv) {
    int ret;
    while (1) {
      ret = check_uptime(HOST, PORT);
      if (ret == 0) {
          printf("Uptime check: %s is up\n", HOST);
      } else {
          printf("Uptime check: %s is down\n", HOST);
      }
      sleep(TIMEOUT);
    }
    return 0;
}