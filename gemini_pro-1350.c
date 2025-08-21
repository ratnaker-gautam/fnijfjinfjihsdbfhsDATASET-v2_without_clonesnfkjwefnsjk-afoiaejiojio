//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct {
  int sockfd;
  struct sockaddr_in addr;
} client_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
client_t clients[MAX_CLIENTS];

void* client_handler(void* arg) {
  int sockfd = ((client_t*)arg)->sockfd;
  char buffer[1024];

  while (1) {
    bzero(buffer, sizeof(buffer));
    read(sockfd, buffer, sizeof(buffer));

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].sockfd > 0 && clients[i].sockfd != sockfd) {
        write(clients[i].sockfd, buffer, strlen(buffer));
      }
    }
    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

int main() {
  int server_sockfd, new_sockfd;
  struct sockaddr_in server_addr, client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  pthread_t threads[MAX_CLIENTS];

  server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd < 0) {
    perror("socket");
    exit(1);
  }

  bzero((char*)&server_addr, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen(server_sockfd, MAX_CLIENTS);

  while (1) {
    new_sockfd = accept(server_sockfd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (new_sockfd < 0) {
      perror("accept");
      exit(1);
    }

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (clients[i].sockfd == 0) {
        clients[i].sockfd = new_sockfd;
        clients[i].addr = client_addr;
        pthread_create(&threads[i], NULL, client_handler, &clients[i]);
        break;
      }
    }
    pthread_mutex_unlock(&mutex);
  }

  close(server_sockfd);
  return 0;
}