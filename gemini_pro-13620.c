//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080

void *handle_client(void *arg) {
  int sock = *(int *)arg;
  char buffer[1024];
  int n;

  while ((n = read(sock, buffer, sizeof(buffer))) > 0) {
    if (strncmp(buffer, "GET / HTTP/1.1", 15) == 0) {
      char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><head><title>My Web Server</title></head><body><h1>Hello, world!</h1></body></html>";
      write(sock, response, strlen(response));
    } else {
      char response[] = "HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n<html><head><title>404 Not Found</title></head><body><h1>Not Found</h1></body></html>";
      write(sock, response, strlen(response));
    }
  }

  close(sock);
  return NULL;
}

int main() {
  int sockfd, newsockfd;
  struct sockaddr_in serv_addr, cli_addr;
  socklen_t clilen;
  pthread_t tid;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Could not create socket");
    return 1;
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Could not bind socket");
    return 1;
  }

  listen(sockfd, 5);

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("Could not accept connection");
      continue;
    }

    pthread_create(&tid, NULL, handle_client, &newsockfd);
  }

  close(sockfd);
  return 0;
}