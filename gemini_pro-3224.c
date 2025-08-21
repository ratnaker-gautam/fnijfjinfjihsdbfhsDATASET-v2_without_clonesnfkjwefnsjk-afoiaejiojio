//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define MAX_MSG_LEN 512

typedef struct {
  int fd;
  char name[32];
  pthread_t thread;
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

void *client_thread(void *arg) {
  client_t *client = (client_t *)arg;
  char buffer[MAX_MSG_LEN];
  int len;

  while ((len = read(client->fd, buffer, sizeof(buffer))) > 0) {

    buffer[len] = '\0';

    printf("%s: %s\n", client->name, buffer);

    for (int i = 0; i < num_clients; i++) {
      if (clients[i].fd != client->fd) {
        write(clients[i].fd, buffer, strlen(buffer));
      }
    }
  }

  close(client->fd);
  num_clients--;
  pthread_exit(NULL);
}

int main() {
  int server_fd, client_fd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len;
  int opt = 1;

  server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    return -1;
  }

  if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
    perror("setsockopt");
    return -1;
  }

  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    return -1;
  }

  if (listen(server_fd, MAX_CLIENTS) < 0) {
    perror("listen");
    return -1;
  }

  printf("Waiting for clients to connect...\n");

  while (1) {
    client_addr_len = sizeof(client_addr);
    client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_fd < 0) {
      perror("accept");
      continue;
    }

    if (num_clients >= MAX_CLIENTS) {
      write(client_fd, "Sorry, the server is full. Please try again later.\n", strlen("Sorry, the server is full. Please try again later.\n"));
      close(client_fd);
      continue;
    }

    char name[32];
    read(client_fd, name, sizeof(name));

    clients[num_clients].fd = client_fd;
    strcpy(clients[num_clients].name, name);
    pthread_create(&clients[num_clients].thread, NULL, client_thread, &clients[num_clients]);
    num_clients++;

    printf("%s joined the chat.\n", name);
  }

  close(server_fd);
  return 0;
}