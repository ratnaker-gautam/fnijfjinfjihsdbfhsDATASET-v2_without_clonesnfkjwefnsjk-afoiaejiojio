//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_ROOMS 10
#define MAX_ITEMS 10

struct room {
  char *name;
  char *description;
  int north, east, south, west;
  int items[MAX_ITEMS];
};

struct player {
  char *name;
  int room;
  int inventory[MAX_ITEMS];
};

struct server {
  int sockfd;
  struct sockaddr_in addr;
  int clients[MAX_CLIENTS];
  struct room rooms[MAX_ROOMS];
  struct player players[MAX_CLIENTS];
};

struct server *server_init() {
  struct server *server = malloc(sizeof(struct server));
  server->sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server->sockfd < 0) {
    perror("socket");
    exit(1);
  }
  memset(&server->addr, 0, sizeof(server->addr));
  server->addr.sin_family = AF_INET;
  server->addr.sin_port = htons(5000);
  server->addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(server->sockfd, (struct sockaddr *)&server->addr, sizeof(server->addr)) < 0) {
    perror("bind");
    exit(1);
  }
  if (listen(server->sockfd, MAX_CLIENTS) < 0) {
    perror("listen");
    exit(1);
  }
  return server;
}

void server_free(struct server *server) {
  close(server->sockfd);
  free(server);
}

void server_add_client(struct server *server, int clientfd) {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (server->clients[i] == -1) {
      server->clients[i] = clientfd;
      break;
    }
  }
}

void server_remove_client(struct server *server, int clientfd) {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    if (server->clients[i] == clientfd) {
      server->clients[i] = -1;
      break;
    }
  }
}

void server_handle_client(struct server *server, int clientfd) {
  char buffer[1024];
  while (recv(clientfd, buffer, sizeof(buffer), 0) > 0) {
    // Process command
    char *command = strtok(buffer, " ");
    if (strcmp(command, "look") == 0) {
      server_send_room_description(server, clientfd);
    } else if (strcmp(command, "go") == 0) {
      char *direction = strtok(NULL, " ");
      server_move_player(server, clientfd, direction);
    } else if (strcmp(command, "take") == 0) {
      char *item = strtok(NULL, " ");
      server_take_item(server, clientfd, item);
    } else if (strcmp(command, "drop") == 0) {
      char *item = strtok(NULL, " ");
      server_drop_item(server, clientfd, item);
    } else if (strcmp(command, "quit") == 0) {
      server_remove_client(server, clientfd);
      close(clientfd);
      break;
    } else {
      server_send_error(server, clientfd, "Unknown command");
    }
  }
}

void server_send_message(struct server *server, int clientfd, char *message) {
  send(clientfd, message, strlen(message), 0);
}

void server_send_error(struct server *server, int clientfd, char *error) {
  server_send_message(server, clientfd, "Error: ");
  server_send_message(server, clientfd, error);
  server_send_message(server, clientfd, "\n");
}

void server_send_room_description(struct server *server, int clientfd) {
  struct room *room = &server->rooms[server->players[clientfd].room];
  server_send_message(server, clientfd, room->description);
  server_send_message(server, clientfd, "\n");
}

void server_move_player(struct server *server, int clientfd, char *direction) {
  struct room *room = &server->rooms[server->players[clientfd].room];
  int new_room = -1;
  if (strcmp(direction, "north") == 0) {
    new_room = room->north;
  } else if (strcmp(direction, "east") == 0) {
    new_room = room->east;
  } else if (strcmp(direction, "south") == 0) {
    new_room = room->south;
  } else if (strcmp(direction, "west") == 0) {
    new_room = room->west;
  }
  if (new_room != -1) {
    server->players[clientfd].room = new_room;
    server_send_room_description(server, clientfd);
  } else {
    server_send_error(server, clientfd, "Invalid direction");
  }
}

void server_take_item(struct server *server, int clientfd, char *item) {
  struct room *room = &server->rooms[server->players[clientfd].room];
  int item_index = -1;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (server->rooms[server->players[clientfd].room].items[i] != -1 && strcmp(server->rooms[server->players[clientfd].room].items[i], item) == 0) {
      item_index = i;
      break;
    }
  }
  if (item_index != -1) {
    server->players[clientfd].inventory[item_index] = server->rooms[server->players[clientfd].room].items[item_index];
    server->rooms[server->players[clientfd].room].items[item_index] = -1;
    server_send_message(server, clientfd, "You have taken the ");
    server_send_message(server, clientfd, item);
    server_send_message(server, clientfd, ".\n");
  } else {
    server_send_error(server, clientfd, "Invalid item");
  }
}

void server_drop_item(struct server *server, int clientfd, char *item) {
  struct room *room = &server->rooms[server->players[clientfd].room];
  int item_index = -1;
  for (int i = 0; i < MAX_ITEMS; i++) {
    if (server->players[clientfd].inventory[i] != -1 && strcmp(server->players[clientfd].inventory[i], item) == 0) {
      item_index = i;
      break;
    }
  }
  if (item_index != -1) {
    server->rooms[server->players[clientfd].room].items[item_index] = server->players[clientfd].inventory[item_index];
    server->players[clientfd].inventory[item_index] = -1;
    server_send_message(server, clientfd, "You have dropped the ");
    server_send_message(server, clientfd, item);
    server_send_message(server, clientfd, ".\n");
  } else {
    server_send_error(server, clientfd, "Invalid item");
  }
}

int main() {
  struct server *server = server_init();
  while (1) {
    int clientfd = accept(server->sockfd, (struct sockaddr *)&server->addr, (socklen_t *)&server->addr);
    if (clientfd < 0) {
      perror("accept");
      continue;
    }
    server_add_client(server, clientfd);
    server_handle_client(server, clientfd);
  }
  server_free(server);
  return 0;
}