//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <time.h>

#define PORT 25
#define MAX 1024
#define SERVER "smtp.example.com"

int main() {
  int sockfd, n;
  struct sockaddr_in serv_addr;
  char send_buffer[MAX];
  char recv_buffer[MAX];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    printf("socket creation failed\n");
    exit(0);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(PORT);
  serv_addr.sin_addr.s_addr = inet_addr(SERVER);

  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    printf("connection failed\n");
    exit(0);
  }

  printf("connected to server\n");

  strcpy(send_buffer, "HELO client.example.com\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  strcpy(send_buffer, "MAIL FROM: user@client.example.com\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  strcpy(send_buffer, "RCPT TO: recipient@example.com\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  strcpy(send_buffer, "DATA\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  strcpy(send_buffer, "Subject: Test Email\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  strcpy(send_buffer, "This is a test email sent using SMTP protocol.\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  strcpy(send_buffer, ".\r\n");
  send(sockfd, send_buffer, strlen(send_buffer), 0);
  recv(sockfd, recv_buffer, MAX, 0);
  printf("server response: %s\n", recv_buffer);

  close(sockfd);
  return 0;
}