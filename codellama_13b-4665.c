//Code Llama-13B DATASET v1.0 Category: Building a IMAP Client ; Style: retro
#include <stdio.h>
  #include <stdlib.h>
  #include <string.h>
  #include <sys/types.h>
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>
  #include <unistd.h>
  #include <errno.h>

  #define PORT 143
  #define BUFSIZE 1024

  int main(int argc, char *argv[]) {
    int sockfd, n;
    char buffer[BUFSIZE];
    struct sockaddr_in servaddr;

    if (argc != 3) {
      fprintf(stderr, "usage: %s <server> <user>\n", argv[0]);
      exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
      perror("socket() failed");
      exit(1);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &servaddr.sin_addr) <= 0) {
      perror("inet_pton() failed");
      exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
      perror("connect() failed");
      exit(1);
    }

    printf("Connected to %s on port %d\n", argv[1], PORT);

    n = snprintf(buffer, BUFSIZE, "USER %s\r\n", argv[2]);
    if (n < 0 || n >= BUFSIZE) {
      fprintf(stderr, "snprintf() failed\n");
      exit(1);
    }

    if (send(sockfd, buffer, n, 0) < 0) {
      perror("send() failed");
      exit(1);
    }

    printf("Sent USER command: %s\n", buffer);

    n = recv(sockfd, buffer, BUFSIZE, 0);
    if (n < 0) {
      perror("recv() failed");
      exit(1);
    }

    printf("Received response: %s\n", buffer);

    n = snprintf(buffer, BUFSIZE, "PASS %s\r\n", argv[3]);
    if (n < 0 || n >= BUFSIZE) {
      fprintf(stderr, "snprintf() failed\n");
      exit(1);
    }

    if (send(sockfd, buffer, n, 0) < 0) {
      perror("send() failed");
      exit(1);
    }

    printf("Sent PASS command: %s\n", buffer);

    n = recv(sockfd, buffer, BUFSIZE, 0);
    if (n < 0) {
      perror("recv() failed");
      exit(1);
    }

    printf("Received response: %s\n", buffer);

    close(sockfd);

    return 0;
  }