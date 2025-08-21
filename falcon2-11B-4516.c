//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
  int server_fd, new_socket, listen_socket, portno, newsockfd, pid;
  struct sockaddr_in server_addr, client_addr;
  char buffer[256];

  // Create socket
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(1);
  }

  // Forcefully attaching socket to the port 8080
  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int))) {
    perror("setsockopt");
    exit(1);
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(8080);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen_socket = 1;
  if (listen(server_fd, 10) < 0) {
    perror("listen");
    exit(1);
  }

  while (1) {
    newsockfd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&portno);
    if (newsockfd < 0) {
      perror("accept");
      exit(1);
    }

    pid = fork();

    if (pid < 0) {
      perror("fork");
      exit(1);
    }

    if (pid == 0) {
      close(newsockfd);
      close(server_fd);

      dup2(newsockfd, STDIN_FILENO);
      dup2(newsockfd, STDOUT_FILENO);
      dup2(newsockfd, STDERR_FILENO);

      execv("./romantic_server", (char *[]){"./romantic_server", NULL});

      exit(0);
    }

    close(newsockfd);
  }

  close(server_fd);

  return 0;
}