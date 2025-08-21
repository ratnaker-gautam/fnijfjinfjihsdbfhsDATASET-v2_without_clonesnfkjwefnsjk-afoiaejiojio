//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_NAME_LEN 32
#define MAX_MSG_LEN 1024
#define SERVER_PORT 5000

struct client {
  int sockfd;
  char name[MAX_NAME_LEN];
  int x, y;
};

struct server {
  int sockfd;
  struct sockaddr_in addr;
  struct client clients[MAX_CLIENTS];
  int num_clients;
};

struct server *server_create() {
  struct server *server = malloc(sizeof(*server));
  if (!server) return NULL;

  server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server->sockfd < 0) {
    free(server);
    return NULL;
  }

  memset(&server->addr, 0, sizeof(server->addr));
  server->addr.sin_family = AF_INET;
  server->addr.sin_addr.s_addr = INADDR_ANY;
  server->addr.sin_port = htons(SERVER_PORT);

  if (bind(server->sockfd, (struct sockaddr *)&server->addr, sizeof(server->addr)) < 0) {
    close(server->sockfd);
    free(server);
    return NULL;
  }

  if (listen(server->sockfd, MAX_CLIENTS) < 0) {
    close(server->sockfd);
    free(server);
    return NULL;
  }

  server->num_clients = 0;

  return server;
}

void server_destroy(struct server *server) {
  close(server->sockfd);
  free(server);
}

int server_add_client(struct server *server, int sockfd) {
  if (server->num_clients >= MAX_CLIENTS) return -1;

  server->clients[server->num_clients].sockfd = sockfd;
  server->clients[server->num_clients].x = 0;
  server->clients[server->num_clients].y = 0;
  server->num_clients++;

  return 0;
}

void server_remove_client(struct server *server, int sockfd) {
  int i;

  for (i = 0; i < server->num_clients; i++) {
    if (server->clients[i].sockfd == sockfd) {
      server->num_clients--;
      memmove(&server->clients[i], &server->clients[i + 1], (server->num_clients - i) * sizeof(struct client));
      break;
    }
  }
}

void server_handle_client(struct server *server, int sockfd) {
  char msg[MAX_MSG_LEN];
  int n;

  while (1) {
    memset(msg, 0, sizeof(msg));

    n = recv(sockfd, msg, sizeof(msg), 0);
    if (n <= 0) {
      server_remove_client(server, sockfd);
      break;
    }

    if (strncmp(msg, "move", 4) == 0) {
      int x, y;

      sscanf(msg, "move %d %d", &x, &y);

      server->clients[sockfd].x += x;
      server->clients[sockfd].y += y;

      printf("%s moved to (%d, %d)\n", server->clients[sockfd].name, server->clients[sockfd].x, server->clients[sockfd].y);
    } else if (strncmp(msg, "say", 3) == 0) {
      char *msg_text = msg + 3;

      printf("%s: %s\n", server->clients[sockfd].name, msg_text);
    } else if (strncmp(msg, "quit", 4) == 0) {
      server_remove_client(server, sockfd);
      break;
    }
  }
}

int main() {
  struct server *server = server_create();
  if (!server) {
    perror("server_create");
    exit(1);
  }

  while (1) {
    int newsockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    newsockfd = accept(server->sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (newsockfd < 0) {
      perror("accept");
      continue;
    }

    printf("New client connected: %s\n", inet_ntoa(client_addr.sin_addr));

    if (server_add_client(server, newsockfd) < 0) {
      close(newsockfd);
      printf("Too many clients connected\n");
      continue;
    }

    server_handle_client(server, newsockfd);
  }

  server_destroy(server);
  return 0;
}