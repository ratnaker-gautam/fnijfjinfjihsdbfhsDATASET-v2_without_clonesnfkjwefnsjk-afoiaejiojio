//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main() {
  int listen_socket, new_socket, portno, clilen;
  struct sockaddr_in serv_addr, cli_addr;
  char buffer[1024];
  char *client;

  listen_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_socket < 0) {
    perror("listen_socket");
    return 1;
  }

  memset(&serv_addr, '0', sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(8888);

  if (bind(listen_socket, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    return 1;
  }

  if (listen(listen_socket, 5) < 0) {
    perror("listen");
    return 1;
  }

  portno = htons(8888);
  printf("Chat server listening on port %d\n", portno);

  for (;;) {
    clilen = sizeof(cli_addr);
    new_socket = accept(listen_socket, (struct sockaddr *) &cli_addr, &clilen);
    if (new_socket < 0) {
      perror("accept");
      return 1;
    }

    client = malloc(sizeof(char) * 1024);
    if (client == NULL) {
      printf("Memory allocation error\n");
      return 1;
    }

    while (1) {
      memset(buffer, 0, 1024);
      read(new_socket, buffer, 1024);
      if (strstr(buffer, "exit")!= NULL) {
        close(new_socket);
        free(client);
        return 0;
      }

      write(new_socket, buffer, strlen(buffer));
    }
  }

  close(new_socket);
  return 0;
}