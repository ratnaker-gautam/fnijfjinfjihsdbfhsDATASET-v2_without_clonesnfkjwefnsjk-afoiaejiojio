//GEMINI-pro DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <signal.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

typedef struct client {
  int sockfd;
  struct sockaddr_in addr;
  int last_ping;
  int last_pong;
} client_t;

client_t clients[MAX_CLIENTS];
int num_clients = 0;

void sigint_handler(int signum) {
  for (int i = 0; i < num_clients; i++) {
    close(clients[i].sockfd);
  }

  exit(0);
}

int main() {
  struct sockaddr_in server_addr;
  int server_sockfd;
  char buffer[BUFFER_SIZE];
  int max_sockfd;
  fd_set read_fds;

  // Create a socket for the server.
  server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_sockfd == -1) {
    perror("socket");
    exit(1);
  }

  // Set the socket options.
  int optval = 1;
  if (setsockopt(server_sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) == -1) {
    perror("setsockopt");
    exit(1);
  }

  // Bind the socket to an address.
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(PORT);
  server_addr.sin_addr.s_addr = INADDR_ANY;
  if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    exit(1);
  }

  // Listen for connections.
  if (listen(server_sockfd, MAX_CLIENTS) == -1) {
    perror("listen");
    exit(1);
  }

  signal(SIGINT, sigint_handler);

  while (1) {
    FD_ZERO(&read_fds);
    FD_SET(server_sockfd, &read_fds);
    max_sockfd = server_sockfd;

    for (int i = 0; i < num_clients; i++) {
      FD_SET(clients[i].sockfd, &read_fds);
      if (clients[i].sockfd > max_sockfd) {
        max_sockfd = clients[i].sockfd;
      }
    }

    if (select(max_sockfd + 1, &read_fds, NULL, NULL, NULL) == -1) {
      perror("select");
      exit(1);
    }

    // Accept new connections.
    if (FD_ISSET(server_sockfd, &read_fds)) {
      int client_sockfd;
      struct sockaddr_in client_addr;
      socklen_t client_addr_len = sizeof(client_addr);
      client_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
      if (client_sockfd == -1) {
        perror("accept");
        continue;
      }

      // Add the new client to the list of clients.
      clients[num_clients].sockfd = client_sockfd;
      clients[num_clients].addr = client_addr;
      clients[num_clients].last_ping = 0;
      clients[num_clients].last_pong = 0;
      num_clients++;
    }

    // Handle data from clients.
    for (int i = 0; i < num_clients; i++) {
      if (FD_ISSET(clients[i].sockfd, &read_fds)) {
        int bytes_received = recv(clients[i].sockfd, buffer, BUFFER_SIZE, 0);
        if (bytes_received == -1) {
          perror("recv");
          close(clients[i].sockfd);
          clients[i] = clients[num_clients - 1];
          num_clients--;
          continue;
        } else if (bytes_received == 0) {
          close(clients[i].sockfd);
          clients[i] = clients[num_clients - 1];
          num_clients--;
          continue;
        }

        // Process the data.
        if (strncmp(buffer, "ping", 4) == 0) {
          // Send a pong back to the client.
          int bytes_sent = send(clients[i].sockfd, "pong", 4, 0);
          if (bytes_sent == -1) {
            perror("send");
            close(clients[i].sockfd);
            clients[i] = clients[num_clients - 1];
            num_clients--;
            continue;
          }
        } else if (strncmp(buffer, "pong", 4) == 0) {
          // Update the client's last pong time.
          clients[i].last_pong = time(NULL);
        }
      }
    }

    // Check for timed out clients.
    time_t now = time(NULL);
    for (int i = 0; i < num_clients; i++) {
      if (now - clients[i].last_pong > 10) {
        // The client has timed out. Close the connection.
        close(clients[i].sockfd);
        clients[i] = clients[num_clients - 1];
        num_clients--;
      }
    }
  }

  return 0;
}