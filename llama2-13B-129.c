//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define BUFFER_SIZE 1024  // size of buffer to store response

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket() failed");
    exit(EXIT_FAILURE);
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(0),  // listen on all available ports
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind() failed");
    exit(EXIT_FAILURE);
  }

  listen(sock, 3);  // listen for 3 connections

  printf("Scanning ports...\n");

  for (int i = 1; i < PORT_RANGE; i++) {
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY
    };
    socklen_t client_len = sizeof(client_addr);
    int client = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client < 0) {
      perror("accept() failed");
      continue;
    }

    char buffer[BUFFER_SIZE];
    int bytes = recv(client, buffer, BUFFER_SIZE, 0);
    if (bytes < 0) {
      perror("recv() failed");
      close(client);
      continue;
    }

    printf("Port %d is open\n", ntohs(client_addr.sin_port));

    // do something with the open port
    close(client);
  }

  close(sock);
  return 0;
}