//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SMTP_PORT 25

int main(int argc, char **argv) {
  if (argc < 5) {
    fprintf(stderr, "Usage: %s <smtp-server> <sender> <recipient> <message>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *smtp_server = argv[1];
  char *sender = argv[2];
  char *recipient = argv[3];
  char *message = argv[4];

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(SMTP_PORT);
  if (inet_aton(smtp_server, &server_addr.sin_addr) == 0) {
    fprintf(stderr, "Invalid SMTP server address: %s\n", smtp_server);
    return EXIT_FAILURE;
  }

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return EXIT_FAILURE;
  }

  char buffer[1024];
  int n;

  // Receive the server's greeting
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  // Send the HELO command
  sprintf(buffer, "HELO %s\r\n", smtp_server);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  // Send the MAIL FROM command
  sprintf(buffer, "MAIL FROM: <%s>\r\n", sender);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  // Send the RCPT TO command
  sprintf(buffer, "RCPT TO: <%s>\r\n", recipient);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  // Send the DATA command
  sprintf(buffer, "DATA\r\n");
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  // Send the message
  sprintf(buffer, "%s\r\n", message);
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }

  // Send the dot to indicate the end of the message
  sprintf(buffer, ".\r\n");
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  // Send the QUIT command
  sprintf(buffer, "QUIT\r\n");
  n = send(sockfd, buffer, strlen(buffer), 0);
  if (n == -1) {
    perror("send");
    return EXIT_FAILURE;
  }
  n = recv(sockfd, buffer, sizeof(buffer), 0);
  if (n == -1) {
    perror("recv");
    return EXIT_FAILURE;
  }
  printf("%s", buffer);

  close(sockfd);

  return EXIT_SUCCESS;
}