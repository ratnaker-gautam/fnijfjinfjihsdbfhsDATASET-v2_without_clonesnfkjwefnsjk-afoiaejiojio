//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_BUF 1024

int main() {
  // create socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("ERROR opening socket");
    exit(1);
  }

  // set up address struct
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = INADDR_ANY;

  // bind socket to local address
  int optval = 1;
  setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&optval, sizeof(optval));
  bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

  // start listening for incoming connections
  listen(sockfd, 3);

  printf("Listening on port 8080...\n");

  // accept connection
  int client_fd = accept(sockfd, NULL, NULL);
  if (client_fd < 0) {
    perror("ERROR accepting connection");
    exit(1);
  }

  printf("Connected to client.\n");

  // receive message from client
  char buf[MAX_BUF];
  bzero(buf, MAX_BUF);
  recv(client_fd, buf, MAX_BUF, 0);
  printf("Received message: %s\n", buf);

  // send message back to client
  send(client_fd, buf, strlen(buf), 0);

  // close client connection
  close(client_fd);

  return 0;
}