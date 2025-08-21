//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  // Establish a connection with the SMTP server.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in servaddr;
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(25);
  servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
    perror("connect");
    exit(EXIT_FAILURE);
  }

  // Send the HELO command to the SMTP server.
  char *helo = "HELO post-apocalyptic-client\r\n";
  if (send(sockfd, helo, strlen(helo), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server.
  char buffer[1024];
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Send the MAIL FROM command to the SMTP server.
  char *mail_from = "MAIL FROM: <from@post-apocalyptic-client.com>\r\n";
  if (send(sockfd, mail_from, strlen(mail_from), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Send the RCPT TO command to the SMTP server.
  char *rcpt_to = "RCPT TO: <to@post-apocalyptic-server.com>\r\n";
  if (send(sockfd, rcpt_to, strlen(rcpt_to), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Send the DATA command to the SMTP server.
  char *data = "DATA\r\n";
  if (send(sockfd, data, strlen(data), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Send the message body to the SMTP server.
  char *message_body = "This is a test message from the post-apocalyptic client.\r\n";
  if (send(sockfd, message_body, strlen(message_body), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Send the dot command to the SMTP server to signify the end of the message.
  char *dot = ".\r\n";
  if (send(sockfd, dot, strlen(dot), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Receive the response from the SMTP server.
  if (recv(sockfd, buffer, sizeof(buffer), 0) == -1) {
    perror("recv");
    exit(EXIT_FAILURE);
  }

  // Send the QUIT command to the SMTP server.
  char *quit = "QUIT\r\n";
  if (send(sockfd, quit, strlen(quit), 0) == -1) {
    perror("send");
    exit(EXIT_FAILURE);
  }

  // Close the connection with the SMTP server.
  close(sockfd);

  return 0;
}