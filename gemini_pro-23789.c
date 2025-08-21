//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAXLINE 1024

void *handle_client(void *arg);

int main() {
  int server_sock, client_sock;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;

  if ((server_sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  if (listen(server_sock, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  while (1) {
    client_addr_len = sizeof(client_addr);
    if ((client_sock = accept(server_sock, (struct sockaddr *) &client_addr, &client_addr_len)) < 0) {
      perror("accept");
      exit(EXIT_FAILURE);
    }

    pthread_t tid;
    if (pthread_create(&tid, NULL, handle_client, (void *) client_sock) < 0) {
      perror("pthread_create");
      exit(EXIT_FAILURE);
    }
  }

  return 0;
}

void *handle_client(void *arg) {
  int client_sock = (int) arg;
  char buffer[MAXLINE];
  while (1) {
    if (recv(client_sock, buffer, MAXLINE, 0) <= 0) {
      perror("recv");
      exit(EXIT_FAILURE);
    }

    printf("Received: %s\n", buffer);
    if (strcmp(buffer, "exit") == 0) {
      printf("Client disconnected\n");
      break;
    }

    if (send(client_sock, buffer, strlen(buffer), 0) < 0) {
      perror("send");
      exit(EXIT_FAILURE);
    }
  }

  close(client_sock);
}