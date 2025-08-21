//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

void handle_sigchld(int sig)
{
  while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(int argc, char *argv[])
{
  int listen_fd, accept_fd, port_number;
  struct sockaddr_in serv_addr;
  char buffer[256];

  listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  serv_addr.sin_port = htons(atoi(argv[1]));

  if (bind(listen_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("ERROR on binding");
    exit(1);
  }

  if (listen(listen_fd, 5) < 0) {
    perror("ERROR on listen");
    exit(1);
  }

  signal(SIGCHLD, handle_sigchld);

  while (1) {
    accept_fd = accept(listen_fd, NULL, NULL);
    if (accept_fd < 0) {
      perror("ERROR on accept");
      exit(1);
    }

    while (1) {
      recv(accept_fd, buffer, 255, 0);
      if (strstr(buffer, "GET /index.html HTTP/1.1\r\n\r\n")!= NULL) {
        printf("Content-Type: text/html\r\n\r\n");
        printf("<h1>Hello, World!</h1>");
      } else {
        printf("HTTP/1.1 404 Not Found\r\nContent-Type: text/html\r\n\r\n");
        printf("<h1>404 Not Found</h1>");
      }

      send(accept_fd, buffer, strlen(buffer), 0);
    }
  }

  close(listen_fd);
  close(accept_fd);

  return 0;
}