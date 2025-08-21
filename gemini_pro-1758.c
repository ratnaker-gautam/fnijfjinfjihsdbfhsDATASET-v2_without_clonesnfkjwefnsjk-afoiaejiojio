//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/epoll.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct client {
  int socket;
  char name[100];
} client;

int create_server_socket(int port) {
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Error creating server socket");
    exit(1);
  }

  int opt = 1;
  if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                 sizeof(opt))) {
    perror("Error setting socket options");
    exit(1);
  }

  struct sockaddr_in server_address;
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = INADDR_ANY;
  server_address.sin_port = htons(port);

  if (bind(server_socket, (struct sockaddr *)&server_address,
             sizeof(server_address)) == -1) {
    perror("Error binding socket to address");
    exit(1);
  }

  if (listen(server_socket, MAX_CLIENTS) == -1) {
    perror("Error listening for connections");
    exit(1);
  }

  return server_socket;
}

void handle_client(int client_socket) {
  char buffer[256];
  while (1) {
    int bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
      perror("Error receiving data from client");
      break;
    }
    if (bytes_received == 0) {
      printf("Client disconnected\n");
      break;
    }

    printf("Received message from client: %s\n", buffer);
    send(client_socket, buffer, bytes_received, 0);
  }

  close(client_socket);
}

int main() {
  int server_socket = create_server_socket(PORT);

  int epoll_fd = epoll_create1(0);
  if (epoll_fd == -1) {
    perror("Error creating epoll instance");
    exit(1);
  }

  struct epoll_event event;
  event.events = EPOLLIN;
  event.data.fd = server_socket;
  if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, server_socket, &event) == -1) {
    perror("Error adding server socket to epoll instance");
    exit(1);
  }

  while (1) {
    struct epoll_event events[MAX_CLIENTS];
    int num_events = epoll_wait(epoll_fd, events, MAX_CLIENTS, -1);
    if (num_events == -1) {
      perror("Error waiting for events");
      break;
    }

    for (int i = 0; i < num_events; i++) {
      if (events[i].data.fd == server_socket) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket == -1) {
          perror("Error accepting client connection");
          continue;
        }

        event.events = EPOLLIN;
        event.data.fd = client_socket;
        if (epoll_ctl(epoll_fd, EPOLL_CTL_ADD, client_socket, &event) == -1) {
          perror("Error adding client socket to epoll instance");
          close(client_socket);
          continue;
        }
      } else {
        handle_client(events[i].data.fd);
      }
    }
  }

  close(server_socket);
  close(epoll_fd);

  return 0;
}