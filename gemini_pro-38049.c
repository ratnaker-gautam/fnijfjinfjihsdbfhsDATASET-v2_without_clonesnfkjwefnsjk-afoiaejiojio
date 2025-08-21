//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_BUF 1024

int main() {
  // Our IMAP client, a humble servant of the mail realm.
  int sockfd;
  char buf[MAX_BUF];
  char *host = "imap.example.com";
  int port = 143;
  struct sockaddr_in servaddr;

  // With eager steps, we establish a connection to the hallowed IMAP server.
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(port);
  servaddr.sin_addr.s_addr = inet_addr(host);
  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    exit(1);
  }

  // We greet the gracious server with a polite "HELLO".
  memset(buf, 0, MAX_BUF);
  snprintf(buf, MAX_BUF, "HELLO example.com\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(1);
  }
  memset(buf, 0, MAX_BUF);
  if (recv(sockfd, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    exit(1);
  }

  // With reverence, we authenticate our humble selves.
  memset(buf, 0, MAX_BUF);
  snprintf(buf, MAX_BUF, "LOGIN username password\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(1);
  }
  memset(buf, 0, MAX_BUF);
  if (recv(sockfd, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    exit(1);
  }

  // We inquire after the bounty of messages in our inbox.
  memset(buf, 0, MAX_BUF);
  snprintf(buf, MAX_BUF, "LIST \"\" *\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(1);
  }
  memset(buf, 0, MAX_BUF);
  while (recv(sockfd, buf, MAX_BUF, 0) > 0) {
    // With gratitude, we traverse the list of messages, each a treasure trove of knowledge.
    puts(buf);
  }

  // We bid farewell to the gracious server.
  memset(buf, 0, MAX_BUF);
  snprintf(buf, MAX_BUF, "LOGOUT\r\n");
  if (send(sockfd, buf, strlen(buf), 0) < 0) {
    perror("send");
    exit(1);
  }
  memset(buf, 0, MAX_BUF);
  if (recv(sockfd, buf, MAX_BUF, 0) < 0) {
    perror("recv");
    exit(1);
  }

  // With profound respect, we close the connection.
  close(sockfd);

  return 0;
}