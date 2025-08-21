//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int sock;
  struct sockaddr_in server;
  char buffer[256];

  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    exit(1);
  }

  server.sin_family = AF_INET;
  server.sin_addr.s_addr = INADDR_ANY;
  server.sin_port = htons(PORT);

  if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
    perror("bind failed");
    exit(1);
  }

  if (listen(sock, 5) < 0) {
    perror("listen failed");
    exit(1);
  }

  printf("Listening for incoming connections...\n");

  while (1) {
    int client_sock;
    socklen_t client_len = sizeof(struct sockaddr_in);
    client_sock = accept(sock, (struct sockaddr *)&server, &client_len);
    if (client_sock < 0) {
      perror("accept failed");
      continue;
    }

    printf("New client connection from IP address %s and port %d\n",
           inet_ntoa(server.sin_addr), ntohs(server.sin_port));

    while (1) {
      int bytes_read = read(client_sock, buffer, 256);
      if (bytes_read < 0) {
        perror("read failed");
        break;
      }

      printf("Received message from client: %s\n", buffer);

      bytes_read = write(client_sock, "Hello, client!", 13);
      if (bytes_read < 0) {
        perror("write failed");
        break;
      }
    }

    close(client_sock);
  }

  close(sock);

  return 0;
}