//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

typedef struct HTTP_HEADER {
  char name[256];
  char value[256];
} HTTP_HEADER;

void handle_client(int sockfd) {
  char buf[BUFFER_SIZE];
  int read_bytes = read(sockfd, buf, BUFFER_SIZE);
  if (read_bytes == -1) {
    perror("Read error");
    close(sockfd);
    return;
  }

  HTTP_HEADER headers[10] = {
    {"Server", "Donald's Web Server"},
    {"Content-Type", "text/html"},
    {"Location", "index.html"}
  };

  write(sockfd, "HTTP/1.1 200 OK\r\n", 24);
  for (int i = 0; i < 10; i++) {
    write(sockfd, headers[i].name, strlen(headers[i].name));
    write(sockfd, ": ", 2);
    write(sockfd, headers[i].value, strlen(headers[i].value));
    write(sockfd, "\r\n", 2);
  }

  write(sockfd, "<!DOCTYPE html>\n", 20);
  write(sockfd, "<html>\n", 6);
  write(sockfd, "<head>\n", 6);
  write(sockfd, "<title>Welcome to Donald's Web Server!</title>\n", 40);
  write(sockfd, "</head>\n", 6);
  write(sockfd, "<body>\n", 6);
  write(sockfd, "<h1>Hello, world!</h1>\n", 26);
  write(sockfd, "</body>\n", 6);
  write(sockfd, "</html>\n", 6);

  close(sockfd);
}

int main() {
  int sockfd;
  struct sockaddr_in sock_addr;
  sock_addr.sin_port = 8080;
  sock_addr.sin_family = AF_INET;
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  bind(sockfd, (struct sockaddr *)&sock_addr, sizeof(sock_addr));

  while (1) {
    handle_client(sockfd);
  }

  return 0;
}