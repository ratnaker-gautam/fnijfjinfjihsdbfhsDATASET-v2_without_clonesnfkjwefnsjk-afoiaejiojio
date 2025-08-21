//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <errno.h>

// What the heck is this?!
#define SMTP_PORT 25

// Oh my god, it's a SMTP client!
int main(int argc, char *argv[]) {
  // What the heck is this for?
  if (argc != 4) {
    printf("Usage: %s <server> <sender> <recipient>\n", argv[0]);
    return 1;
  }

  // Holy moly, a socket!
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  // What the heck is this sockaddr_in?
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  if (inet_aton(argv[1], &server_addr.sin_addr) == 0) {
    perror("inet_aton");
    return 1;
  }

  // Oh my god, it's connecting!
  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect");
    return 1;
  }

  // What the heck is this buffer?
  char buffer[1024];

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Oh my god, it's sending HELO!
  sprintf(buffer, "HELO %s\r\n", argv[1]);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Oh my god, it's sending MAIL FROM!
  sprintf(buffer, "MAIL FROM: <%s>\r\n", argv[2]);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Oh my god, it's sending RCPT TO!
  sprintf(buffer, "RCPT TO: <%s>\r\n", argv[3]);
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Oh my god, it's sending DATA!
  sprintf(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // What the heck is this?
  printf("Enter your email body (end with a single period on a line by itself):\n");
  char line[1024];
  while (fgets(line, 1024, stdin) != NULL) {
    if (strcmp(line, ".\n") == 0) {
      break;
    }

    // Oh my god, it's sending the email body!
    if (send(sockfd, line, strlen(line), 0) < 0) {
      perror("send");
      return 1;
    }
  }

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Oh my god, it's sending QUIT!
  sprintf(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
    perror("send");
    return 1;
  }

  // What the heck is this recv?
  if (recv(sockfd, buffer, 1024, 0) < 0) {
    perror("recv");
    return 1;
  }

  // Holy moly, it's done!
  close(sockfd);
  return 0;
}