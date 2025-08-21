//LLAMA2-13B DATASET v1.0 Category: Chat server ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(PORT),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 3) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for connections...\n");

  int client_sock;
  socklen_t client_len = sizeof(struct sockaddr_in);
  while (1) {
    client_sock = accept(sock, (struct sockaddr *)&server_addr, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    printf("New client connected: %s\n", inet_ntoa(server_addr.sin_addr));

    char buffer[1024];
    while (read(client_sock, buffer, 1023) > 0) {
      printf("Client message: %s\n", buffer);
      send(client_sock, "Hello, client!", 13, 0);
    }

    close(client_sock);
  }

  close(sock);
  return 0;
}