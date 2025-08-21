//GEMINI-pro DATASET v1.0 Category: Building a HTTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define HTTP_PORT 80

int main(int argc, char **argv) {
  if (argc != 3) {
    printf("Usage: %s <hostname> <path>\n", argv[0]);
    return 1;
  }

  char *hostname = argv[1];
  char *path = argv[2];

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(HTTP_PORT);
  server_addr.sin_addr.s_addr = inet_addr(hostname);

  if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("connect");
    return 1;
  }

  char request[BUFFER_SIZE];
  snprintf(request, BUFFER_SIZE, "GET %s HTTP/1.1\r\nHost: %s\r\n\r\n", path, hostname);

  if (send(sockfd, request, strlen(request), 0) == -1) {
    perror("send");
    return 1;
  }

  char response[BUFFER_SIZE];
  int bytes_received;
  while ((bytes_received = recv(sockfd, response, BUFFER_SIZE, 0)) > 0) {
    printf("%s", response);
  }

  if (bytes_received == -1) {
    perror("recv");
    return 1;
  }

  close(sockfd);

  return 0;
}