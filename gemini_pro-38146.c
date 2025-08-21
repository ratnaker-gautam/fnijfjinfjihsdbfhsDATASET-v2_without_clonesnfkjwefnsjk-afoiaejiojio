//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  int server_sockfd, client_sockfd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  char buf[1024];

  if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    return -1;
  }

  bzero(&server_addr, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(80);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return -1;
  }

  if (listen(server_sockfd, 5) < 0) {
    perror("listen");
    return -1;
  }

  while (1) {
    client_addr_len = sizeof(client_addr);
    if ((client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len)) < 0) {
      perror("accept");
      continue;
    }

    memset(buf, 0, sizeof(buf));
    if (read(client_sockfd, buf, sizeof(buf)) < 0) {
      perror("read");
      continue;
    }

    printf("[%s] %s\n", inet_ntoa(client_addr.sin_addr), buf);

    memset(buf, 0, sizeof(buf));
    sprintf(buf, "HTTP/1.1 200 OK\nContent-Type: text/html\n\n<h1>Elementary, my dear Watson!</h1>");
    if (write(client_sockfd, buf, strlen(buf)) < 0) {
      perror("write");
      continue;
    }

    close(client_sockfd);
  }

  close(server_sockfd);
  return 0;
}