//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
  struct sockaddr_in server_addr;
  int server_fd, client_fd;
  char buffer[1024], response[1024];

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd < 0) {
    perror("socket");
    return -1;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  server_addr.sin_port = htons(8080);

  if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return -1;
  }

  if (listen(server_fd, 10) < 0) {
    perror("listen");
    return -1;
  }

  while (1) {
    client_fd = accept(server_fd, (struct sockaddr *) NULL, NULL);
    if (client_fd < 0) {
      perror("accept");
      return -1;
    }

    recv(client_fd, buffer, sizeof(buffer), 0);

    if (strncmp(buffer, "GET / HTTP/1.1", 15) == 0) {
      snprintf(response, sizeof(response),
               "HTTP/1.1 200 OK\r\n"
               "Content-Type: text/html\r\n"
               "\r\n"
               "<html><body><h1>Hello, World!</h1></body></html>\r\n");
    } else {
      snprintf(response, sizeof(response),
               "HTTP/1.1 404 Not Found\r\n"
               "Content-Type: text/plain\r\n"
               "\r\n"
               "404 Not Found\r\n");
    }

    send(client_fd, response, strlen(response), 0);
    close(client_fd);
  }

  close(server_fd);
  return 0;
}