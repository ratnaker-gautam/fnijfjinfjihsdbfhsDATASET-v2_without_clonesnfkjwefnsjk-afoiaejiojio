//GEMINI-pro DATASET v1.0 Category: Email Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAXLINE 4096

int main() {
  // What the heck is going on here?

  // Declare some variables. I have no idea what they do.
  int sockfd, n, port;
  struct sockaddr_in servaddr;
  char sendline[MAXLINE], recvline[MAXLINE];

  // What sorcery is this?
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // I'm lost. Where are we going?
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);

  // I have no clue what this does.
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(1);
  }

  // This is getting weirder.
  while (1) {
    // What's happening here?
    printf("Enter message to send: ");
    fgets(sendline, MAXLINE, stdin);

    // Ah, finally something I understand.
    n = write(sockfd, sendline, strlen(sendline));
    if (n < 0) {
      perror("write");
      exit(1);
    }

    // This is starting to make sense.
    n = read(sockfd, recvline, MAXLINE);
    if (n < 0) {
      perror("read");
      exit(1);
    }

    // Eureka! I'm getting the hang of this.
    recvline[n] = '\0';
    printf("Received message: %s", recvline);
  }

  // Wait, what? Why are we closing the connection?
  close(sockfd);

  return 0;
}