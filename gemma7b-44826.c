//Gemma-7B DATASET v1.0 Category: Building a POP3 Client ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define POP3_HOST "pop.gmail.com"
#define POP3_PORT 995
#define POP3_USER "your_email@gmail.com"
#define POP3_PASS "your_password"

int main() {
  int sockfd, n, recv_len;
  char buf[1024], msg[1024], *p, *a;
  struct sockaddr_in sock_addr;
  FILE *fp;

  // Create a socket
  sockfd = socket(AF_INET, SOCK_STREAM, htons(POP3_PORT));
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Connect to the POP3 server
  sock_addr.sin_family = AF_INET;
  sock_addr.sin_port = htons(POP3_PORT);
  sock_addr.sin_addr.s_addr = inet_addr(POP3_HOST);
  if (connect(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr)) < 0) {
    perror("Error connecting to POP3 server");
    exit(1);
  }

  // Login to the POP3 server
  sprintf(buf, "USER %s\r\n", POP3_USER);
  write(sockfd, buf, strlen(buf));
  recv(sockfd, buf, 1024, 0);

  sprintf(buf, "PASS %s\r\n", POP3_PASS);
  write(sockfd, buf, strlen(buf));
  recv(sockfd, buf, 1024, 0);

  // List all messages
  sprintf(buf, "LIST\r\n");
  write(sockfd, buf, strlen(buf));
  recv(sockfd, buf, 1024, 0);

  // Download a message
  sprintf(buf, "RETR %d\r\n", 1);
  write(sockfd, buf, strlen(buf));
  recv(sockfd, msg, 1024, 0);

  // Save the message to a file
  fp = fopen("message.txt", "w");
  fprintf(fp, "%s", msg);
  fclose(fp);

  // Close the socket
  close(sockfd);

  return 0;
}