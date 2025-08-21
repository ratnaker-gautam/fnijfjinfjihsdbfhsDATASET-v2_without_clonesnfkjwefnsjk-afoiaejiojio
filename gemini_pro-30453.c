//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
  if (argc < 4) {
    printf("Usage: %s <server-ip> <username> <password>\n", argv[0]);
    return 1;
  }

  char* server_ip = argv[1];
  char* username = argv[2];
  char* password = argv[3];

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_port = htons(21);
  if (inet_pton(AF_INET, server_ip, &servaddr.sin_addr) <= 0) {
    perror("inet_pton");
    return 1;
  }

  if (connect(sockfd, (struct sockaddr*)&servaddr, sizeof(servaddr)) < 0) {
    perror("connect");
    return 1;
  }

  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  printf("%s", buffer);

  char username_buf[1024];
  memset(username_buf, 0, sizeof(username_buf));
  snprintf(username_buf, sizeof(username_buf), "USER %s\r\n", username);
  if (send(sockfd, username_buf, strlen(username_buf), 0) < 0) {
    perror("send");
    return 1;
  }

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  printf("%s", buffer);

  char password_buf[1024];
  memset(password_buf, 0, sizeof(password_buf));
  snprintf(password_buf, sizeof(password_buf), "PASS %s\r\n", password);
  if (send(sockfd, password_buf, strlen(password_buf), 0) < 0) {
    perror("send");
    return 1;
  }

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  printf("%s", buffer);

  char command_buf[1024];
  memset(command_buf, 0, sizeof(command_buf));
  snprintf(command_buf, sizeof(command_buf), "TYPE I\r\n");
  if (send(sockfd, command_buf, strlen(command_buf), 0) < 0) {
    perror("send");
    return 1;
  }

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  printf("%s", buffer);

  char filename_buf[1024];
  memset(filename_buf, 0, sizeof(filename_buf));
  snprintf(filename_buf, sizeof(filename_buf), "RETR %s\r\n", argv[4]);
  if (send(sockfd, filename_buf, strlen(filename_buf), 0) < 0) {
    perror("send");
    return 1;
  }

  FILE* fp = fopen(argv[4], "wb");
  if (fp == NULL) {
    perror("fopen");
    return 1;
  }

  memset(buffer, 0, sizeof(buffer));
  while (recv(sockfd, buffer, sizeof(buffer), 0) > 0) {
    fwrite(buffer, 1, sizeof(buffer), fp);
    memset(buffer, 0, sizeof(buffer));
  }

  fclose(fp);

  memset(buffer, 0, sizeof(buffer));
  if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
    perror("recv");
    return 1;
  }

  printf("%s", buffer);

  close(sockfd);

  return 0;
}