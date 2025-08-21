//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_MSG_LEN 256

int main(int argc, char *argv[]) {
  int sockfd, new_fd;  // listen on sock_fd, new connection on new_fd
  struct sockaddr_in server_addr, client_addr;
  socklen_t sin_size;
  char buffer[MAX_MSG_LEN];
  char message[MAX_MSG_LEN];
  int i;

  // create socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // set up address structure
  memset((char *) &server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(1234);

  // bind socket to address
  if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // listen for connections
  if (listen(sockfd, MAX_CLIENTS) < 0) {
    perror("listen");
    exit(1);
  }

  printf("Server listening on port %d\n", server_addr.sin_port);

  while (1) {
    sin_size = sizeof(client_addr);
    new_fd = accept(sockfd, (struct sockaddr *) &client_addr, &sin_size);
    if (new_fd == -1) {
      perror("accept");
      exit(1);
    }

    printf("Connection accepted from %s\n", inet_ntoa(client_addr.sin_addr));

    while (1) {
      bzero(buffer, MAX_MSG_LEN);
      read(new_fd, buffer, MAX_MSG_LEN);
      if (strncmp(buffer, "exit", 4) == 0) {
        printf("Client sent exit message\n");
        break;
      }
      printf("Client sent: %s\n", buffer);
      bzero(message, MAX_MSG_LEN);
      sprintf(message, "Server response: %s\n", buffer);
      write(new_fd, message, strlen(message));
    }

    close(new_fd);
  }

  return 0;
}