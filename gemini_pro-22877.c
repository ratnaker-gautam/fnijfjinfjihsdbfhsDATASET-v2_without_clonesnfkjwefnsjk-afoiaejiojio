//GEMINI-pro DATASET v1.0 Category: Networking ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

struct client_data {
  int socket;
  char buffer[MAX_BUFFER_SIZE];
  size_t buffer_size;
  bool is_authenticated;
};

struct server_data {
  int server_socket;
  struct client_data clients[MAX_CONNECTIONS];
  int num_clients;
};

void init_server_data(struct server_data *server) {
  server->server_socket = -1;
  server->num_clients = 0;
  for (int i = 0; i < MAX_CONNECTIONS; i++) {
    server->clients[i].socket = -1;
    server->clients[i].buffer_size = 0;
    server->clients[i].is_authenticated = false;
  }
}

int create_server_socket(const char *port) {
  struct addrinfo hints, *result, *rp;
  int s, sfd;

  memset(&hints, 0, sizeof(struct addrinfo));
  hints.ai_family = AF_UNSPEC;     
  hints.ai_socktype = SOCK_STREAM; 
  hints.ai_flags = AI_PASSIVE;    

  if (getaddrinfo(NULL, port, &hints, &result) != 0) {
    perror("getaddrinfo");
    return -1;
  }

  for (rp = result; rp != NULL; rp = rp->ai_next) {
    sfd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
    if (sfd == -1)
      continue;

    if (bind(sfd, rp->ai_addr, rp->ai_addrlen) == 0)
      break; 

    close(sfd);
  }

  if (rp == NULL) {
    perror("Could not bind");
    freeaddrinfo(result);
    return -1;
  }

  freeaddrinfo(result); 

  s = listen(sfd, SOMAXCONN); 
  if (s == -1) {
    perror("listen");
    close(sfd);
    return -1;
  }

  return sfd;
}

int accept_client_connection(int server_socket) {
  struct sockaddr_storage client_addr; 
  socklen_t client_addr_len = sizeof(client_addr);
  int client_socket;

  client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
  if (client_socket == -1) {
    perror("accept");
    return -1;
  }

  return client_socket;
}

void handle_client_connection(struct server_data *server, int client_socket) {
  int nbytes;
  char buffer[MAX_BUFFER_SIZE];

  while ((nbytes = recv(client_socket, buffer, MAX_BUFFER_SIZE - 1, 0)) > 0) {
    buffer[nbytes] = '\0';

    if (strcmp(buffer, "AUTH") == 0) {
      send(client_socket, "Enter password:", 15, 0);
    } else if (strcmp(buffer, "QUIT") == 0) {
      send(client_socket, "Goodbye!", 8, 0);
      close(client_socket);
      break;
    } else if (!server->clients[client_socket].is_authenticated) {
      if (strcmp(buffer, "password123") == 0) {
        server->clients[client_socket].is_authenticated = true;
        send(client_socket, "Authentication successful", 25, 0);
      } else {
        send(client_socket, "Invalid password", 16, 0);
      }
    } else {
      printf("Received: %s\n", buffer);
      send(client_socket, "Echo: ", 6, 0);
      send(client_socket, buffer, nbytes, 0);
    }
  }

  if (nbytes == 0) {
    printf("Client disconnected: %d\n", client_socket);
    close(client_socket);
  } else if (nbytes == -1) {
    perror("recv");
  }
}

int main(int argc, char *argv[]) {
  struct server_data server;
  int client_socket;

  if (argc != 2) {
    fprintf(stderr, "Usage: %s <port>\n", argv[0]);
    return EXIT_FAILURE;
  }

  init_server_data(&server);

  server.server_socket = create_server_socket(argv[1]);
  if (server.server_socket == -1) {
    return EXIT_FAILURE;
  }

  printf("Server listening on port %s\n", argv[1]);

  while (true) {
    client_socket = accept_client_connection(server.server_socket);
    if (client_socket == -1) {
      perror("accept_client_connection");
      continue;
    }

    if (server.num_clients >= MAX_CONNECTIONS) {
      printf("Max connections reached. Rejecting new connection.\n");
      close(client_socket);
      continue;
    }

    server.clients[client_socket].socket = client_socket;
    server.num_clients++;

    printf("New client connected: %d\n", client_socket);

    handle_client_connection(&server, client_socket);

    server.num_clients--;
  }

  close(server.server_socket);

  return EXIT_SUCCESS;
}