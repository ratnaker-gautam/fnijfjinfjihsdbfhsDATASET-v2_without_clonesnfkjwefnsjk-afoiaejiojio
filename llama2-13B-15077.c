//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BRAVE_PORT_RANGE 1024

int main(void) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(BRAVE_PORT_RANGE),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    return 1;
  }

  printf("Brave Port Scanner v1.0\n");
  printf("Scanning ports...\n");

  int client_sock;
  socklen_t client_len = sizeof(struct sockaddr_in);
  struct sockaddr_in client_addr;

  while (1) {
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    printf("Connected to %s on port %d\n",
           inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    char buffer[1024];
    int bytes_read = read(client_sock, buffer, 1024);
    if (bytes_read < 0) {
      perror("read failed");
      close(client_sock);
      continue;
    }

    printf("Received message: %s\n", buffer);

    close(client_sock);
  }

  close(sock);

  return 0;
}