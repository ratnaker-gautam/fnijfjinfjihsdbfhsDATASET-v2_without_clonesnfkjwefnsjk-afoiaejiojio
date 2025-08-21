//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main()
{
  // Open a listening socket on port 8080
  int listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd == -1)
  {
    perror("socket");
    return 1;
  }

  // Bind the socket to the address 0.0.0.0 (all interfaces)
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(8080);

  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1)
  {
    perror("bind");
    return 1;
  }

  // Listen for incoming connections
  if (listen(listenfd, 10) == -1)
  {
    perror("listen");
    return 1;
  }

  // Accept incoming connections
  struct sockaddr_in clientaddr;
  socklen_t clientaddr_len = sizeof(clientaddr);
  int connfd;

  while ((connfd = accept(listenfd, (struct sockaddr *)&clientaddr, &clientaddr_len)) != -1)
  {
    // Read the HTTP request from the client
    char request[4096];
    int n = read(connfd, request, sizeof(request) - 1);
    if (n == -1)
    {
      perror("read");
      close(connfd);
      continue;
    }

    request[n] = '\0';

    // Parse the HTTP request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is a GET request
    if (strcmp(method, "GET") != 0)
    {
      // Send a 405 Method Not Allowed response
      char response[] = "HTTP/1.1 405 Method Not Allowed\r\n\r\n";
      write(connfd, response, sizeof(response) - 1);
      close(connfd);
      continue;
    }

    // Check if the path is valid
    if (strcmp(path, "/") != 0)
    {
      // Send a 404 Not Found response
      char response[] = "HTTP/1.1 404 Not Found\r\n\r\n";
      write(connfd, response, sizeof(response) - 1);
      close(connfd);
      continue;
    }

    // Send a 200 OK response
    char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, world!</h1></body></html>";
    write(connfd, response, sizeof(response) - 1);

    // Close the connection
    close(connfd);
  }

  // Close the listening socket
  close(listenfd);

  return 0;
}