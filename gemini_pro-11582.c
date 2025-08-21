//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct {
  int sockfd;
  char name[20];
} client_info_t;

int main() {
  int listenfd, connfd, ret;
  struct sockaddr_in servaddr, cliaddr;
  client_info_t clients[MAX_CLIENTS];
  int clients_count = 0;

  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("socket creation failed");
    return 1;
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
  servaddr.sin_port = htons(PORT);

  ret = bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
  if (ret < 0) {
    perror("bind failed");
    return 1;
  }

  ret = listen(listenfd, MAX_CLIENTS);
  if (ret < 0) {
    perror("listen failed");
    return 1;
  }

  printf("Server is listening on port %d\n", PORT);

  while (1) {
    socklen_t clilen = sizeof(cliaddr);
    connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
    if (connfd < 0) {
      perror("accept failed");
      continue;
    }

    if (clients_count >= MAX_CLIENTS) {
      send(connfd, "Server is full, try again later\n", strlen("Server is full, try again later\n"), 0);
      close(connfd);
      continue;
    }

    printf("New client connected from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    char welcome_msg[] = "Welcome to the chat server!\n";
    send(connfd, welcome_msg, strlen(welcome_msg), 0);

    char name[20];
    recv(connfd, name, sizeof(name), 0);
    printf("Client %s has joined the chat\n", name);

    clients[clients_count].sockfd = connfd;
    strcpy(clients[clients_count].name, name);
    clients_count++;

    int i;
    for (i = 0; i < clients_count; i++) {
      char msg[255];
      sprintf(msg, "%s has joined the chat\n", name);
      send(clients[i].sockfd, msg, strlen(msg), 0);
    }

    while (1) {
      char msg[255];
      ret = recv(connfd, msg, sizeof(msg), 0);
      if (ret <= 0) {
        printf("Client %s has left the chat\n", clients[i].name);
        close(connfd);
        break;
      }

      for (i = 0; i < clients_count; i++) {
        if (clients[i].sockfd != connfd) {
          char broadcast_msg[255];
          sprintf(broadcast_msg, "%s: %s", clients[i].name, msg);
          send(clients[i].sockfd, broadcast_msg, strlen(broadcast_msg), 0);
        }
      }
    }
  }

  close(listenfd);
  return 0;
}