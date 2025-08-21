//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_LINE 1024

int main()
{
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  char buffer[MAX_LINE];

  sockfd = socket(AF_INET, SOCK_STREAM, 0);

  if (sockfd < 0) {
    perror("Couldn't open socket");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(8080);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Couldn't bind socket");
    exit(1);
  }

  listen(sockfd, 5);

  while(1) {
    clilen = sizeof(cli_addr);

    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

    if (newsockfd < 0) {
      perror("Couldn't accept connection");
      exit(1);
    }

    while(1) {
      memset(buffer, 0, MAX_LINE);

      read(newsockfd, buffer, MAX_LINE);

      if (strcmp(buffer, "GET / HTTP/1.1\r\n") == 0) {
        char response[] = "HTTP/1.1 200 OK\r\n"
                           "Content-Type: text/html\r\n"
                           "\r\n"
                           "<html><body><h1>Hello, world!</h1></body></html>\r\n";

        write(newsockfd, response, strlen(response));
      } else {
        char response[] = "HTTP/1.1 404 Not Found\r\n"
                           "Content-Type: text/html\r\n"
                           "\r\n"
                           "<html><body><h1>404 Not Found</h1></body></html>\r\n";

        write(newsockfd, response, strlen(response));
      }

      close(newsockfd);
    }
  }

  close(sockfd);

  return 0;
}