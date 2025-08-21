//Code Llama-13B DATASET v1.0 Category: Simple Web Server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CONNECTIONS 10
#define MAX_REQUEST_LEN 1024
#define HTTP_PORT 80

int main(int argc, char *argv[]) {
  int listen_fd, conn_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_len = sizeof(client_addr);
  char request[MAX_REQUEST_LEN];
  char response[] = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body>Hello, world!</body></html>";

  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd == -1) {
    perror("socket");
    exit(1);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(HTTP_PORT);

  if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  if (listen(listen_fd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    exit(1);
  }

  printf("Listening on port %d\n", HTTP_PORT);

  while (1) {
    conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
    if (conn_fd == -1) {
      perror("accept");
      continue;
    }

    read(conn_fd, request, MAX_REQUEST_LEN);
    printf("Received request: %s\n", request);

    write(conn_fd, response, strlen(response));
    close(conn_fd);
  }

  close(listen_fd);
  return 0;
}