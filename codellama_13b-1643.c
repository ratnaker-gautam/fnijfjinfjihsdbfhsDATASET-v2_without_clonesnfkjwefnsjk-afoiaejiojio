//Code Llama-13B DATASET v1.0 Category: Network Ping Test ; Style: paranoid
// paranoid_ping_test.c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define HOST "www.example.com"
#define BUFLEN 512

int main(int argc, char *argv[]) {
  int sockfd, n;
  struct sockaddr_in server;
  char buf[BUFLEN];
  char *hostname;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <hostname>\n", argv[0]);
    exit(1);
  }

  hostname = argv[1];

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  server.sin_addr.s_addr = inet_addr(hostname);
  server.sin_family = AF_INET;
  server.sin_port = htons(80);

  if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("connect");
    exit(1);
  }

  printf("Connected to %s on port 80\n", hostname);

  while (1) {
    n = recv(sockfd, buf, BUFLEN, 0);
    if (n < 0) {
      perror("recv");
      break;
    }

    if (n == 0) {
      printf("Connection closed\n");
      break;
    }

    printf("%s\n", buf);
  }

  close(sockfd);

  return 0;
}