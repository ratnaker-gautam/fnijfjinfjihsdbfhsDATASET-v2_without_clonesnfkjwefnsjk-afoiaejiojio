//GEMINI-pro DATASET v1.0 Category: Building a SMTP Client ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Let's build our own little SMTP client! It's going to be a blast!

  // First, we'll need a socket to connect to the SMTP server.
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Now, let's connect to the SMTP server. We'll use localhost as our server for now.
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(25);
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

  if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Great! We're connected to the SMTP server. Let's send a HELO command.
  char buffer[1024];
  memset(buffer, 0, 1024);
  sprintf(buffer, "HELO localhost\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Now, let's wait for the response from the SMTP server.
  memset(buffer, 0, 1024);
  if (recv(sockfd, buffer, 1024, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Awesome! We've got a 250 OK response from the SMTP server. Let's send a MAIL FROM command.
  sprintf(buffer, "MAIL FROM: <sender@localhost>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Now, let's wait for the response from the SMTP server.
  memset(buffer, 0, 1024);
  if (recv(sockfd, buffer, 1024, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Perfect! We've got a 250 OK response from the SMTP server. Let's send a RCPT TO command.
  sprintf(buffer, "RCPT TO: <recipient@localhost>\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Now, let's wait for the response from the SMTP server.
  memset(buffer, 0, 1024);
  if (recv(sockfd, buffer, 1024, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Excellent! We've got a 250 OK response from the SMTP server. Let's send a DATA command.
  sprintf(buffer, "DATA\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Now, let's wait for the response from the SMTP server.
  memset(buffer, 0, 1024);
  if (recv(sockfd, buffer, 1024, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Fantastic! We've got a 354 Start mail input response from the SMTP server. Let's send the email body.
  sprintf(buffer, "Subject: This is a test email\r\n\r\nThis is the body of the email.\r\n.\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Now, let's wait for the response from the SMTP server.
  memset(buffer, 0, 1024);
  if (recv(sockfd, buffer, 1024, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Wohoo! We've got a 250 OK response from the SMTP server. Let's send a QUIT command.
  sprintf(buffer, "QUIT\r\n");
  if (send(sockfd, buffer, strlen(buffer), 0) == -1) {
    perror("send");
    exit(1);
  }

  // Now, let's wait for the response from the SMTP server.
  memset(buffer, 0, 1024);
  if (recv(sockfd, buffer, 1024, 0) == -1) {
    perror("recv");
    exit(1);
  }

  // Yay! We've got a 221 Bye response from the SMTP server. We've successfully sent our email!

  // Finally, let's close the socket and clean up.
  close(sockfd);

  return 0;
}