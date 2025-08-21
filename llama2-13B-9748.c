//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CLIENTS 100

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <IP_address>\n", argv[0]);
    return 1;
  }

  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket creation failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(80),
    .sin_addr.s_addr = inet_addr(argv[1]),
  };

  if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("connect failed");
    return 1;
  }

  char buffer[256];
  printf("Scanning ports %d to %d...\n", PORT_RANGE, PORT_RANGE);

  for (int i = PORT_RANGE; i > 0; --i) {
    struct sockaddr_in client_addr = {
      .sin_family = AF_INET,
      .sin_port = htons(i),
      .sin_addr.s_addr = INADDR_ANY,
    };

    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sock < 0) {
      perror("socket creation failed");
      continue;
    }

    if (bind(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
      perror("bind failed");
      close(client_sock);
      continue;
    }

    if (listen(client_sock, MAX_CLIENTS) < 0) {
      perror("listen failed");
      close(client_sock);
      continue;
    }

    printf("Listening on port %d...\n", i);

    while (1) {
      int client_len = recv(client_sock, buffer, 256, 0);
      if (client_len <= 0) {
        break;
      }

      printf("Received message from client: %s\n", buffer);

      send(sock, buffer, client_len, 0);
    }

    close(client_sock);
  }

  close(sock);
  return 0;
}