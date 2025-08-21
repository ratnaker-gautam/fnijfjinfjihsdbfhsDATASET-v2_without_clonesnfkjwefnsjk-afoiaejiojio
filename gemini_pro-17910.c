//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sockfd, newsockfd, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[256];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    return 1;
  }

  bzero((char *)&serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    return 1;
  }

  listen(sockfd, 5);

  clilen = sizeof(cli_addr);

  while (1) {
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      return 1;
    }

    bzero(buffer, 256);
    if (read(newsockfd, buffer, 255) < 0) {
      perror("read");
      return 1;
    }

    if (strstr(buffer, "GET / HTTP/1.1") != NULL) {
      write(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>", 128);
    } else if (strstr(buffer, "POST / HTTP/1.1") != NULL) {
      write(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Thank you for your submission!</h1></body></html>", 128);
    } else if (strstr(buffer, "PUT / HTTP/1.1") != NULL) {
      write(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Your changes have been saved.</h1></body></html>", 128);
    } else if (strstr(buffer, "DELETE / HTTP/1.1") != NULL) {
      write(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Your item has been deleted.</h1></body></html>", 128);
    } else {
      write(newsockfd, "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>", 128);
    }

    close(newsockfd);
  }

  close(sockfd);

  return 0;
}