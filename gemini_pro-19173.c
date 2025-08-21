//GEMINI-pro DATASET v1.0 Category: Building a IMAP Client ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_LINE 512
#define PORT 143

int main(int argc, char **argv) {
  int sockfd;
  struct sockaddr_in server_addr;
  char buffer[MAX_LINE];
  char *hostname;
  char *username;
  char *password;

  if (argc != 4) {
    printf("Usage: %s hostname username password\n", argv[0]);
    exit(1);
  }

  hostname = argv[1];
  username = argv[2];
  password = argv[3];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error: socket");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = inet_addr(hostname);

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Error: connect");
    exit(1);
  }

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, MAX_LINE, 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "USER %s\r\n", username);
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, MAX_LINE, 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "PASS %s\r\n", password);
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, MAX_LINE, 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "LIST INBOX\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, MAX_LINE, 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "RETRIEVE 1\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, MAX_LINE, 0);
  printf("%s", buffer);

  memset(buffer, 0, sizeof(buffer));
  sprintf(buffer, "QUIT\r\n");
  send(sockfd, buffer, strlen(buffer), 0);

  memset(buffer, 0, sizeof(buffer));
  recv(sockfd, buffer, MAX_LINE, 0);
  printf("%s", buffer);

  close(sockfd);
  return 0;
}