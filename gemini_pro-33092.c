//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CONNECTIONS 10
#define MAX_BUFFER_SIZE 1024

typedef struct {
  int sockfd;
  char *buffer;
  int buffer_size;
  int buffer_pos;
  int is_reading;
  int is_writing;
} connection_t;

connection_t *connections[MAX_CONNECTIONS];
int num_connections = 0;

void on_connect(int sockfd) {
  if (num_connections >= MAX_CONNECTIONS) {
    close(sockfd);
    return;
  }

  connection_t *connection = malloc(sizeof(connection_t));
  memset(connection, 0, sizeof(connection_t));
  connection->sockfd = sockfd;
  connection->buffer = malloc(MAX_BUFFER_SIZE);
  connection->buffer_size = MAX_BUFFER_SIZE;
  connection->buffer_pos = 0;
  connection->is_reading = 1;
  connection->is_writing = 0;

  connections[num_connections++] = connection;
}

void on_read(connection_t *connection) {
  int bytes_read = read(connection->sockfd, connection->buffer + connection->buffer_pos, connection->buffer_size - connection->buffer_pos);
  if (bytes_read <= 0) {
    close(connection->sockfd);
    free(connection->buffer);
    free(connection);
    return;
  }

  connection->buffer_pos += bytes_read;

  if (!connection->is_writing) {
    on_write(connection);
  }
}

void on_write(connection_t *connection) {
  int bytes_written = write(connection->sockfd, connection->buffer + connection->buffer_pos, connection->buffer_size - connection->buffer_pos);
  if (bytes_written <= 0) {
    close(connection->sockfd);
    free(connection->buffer);
    free(connection);
    return;
  }

  connection->buffer_pos += bytes_written;

  if (connection->buffer_pos == connection->buffer_size) {
    connection->buffer_pos = 0;
    connection->is_writing = 0;
  }
}

int main() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    return 1;
  }

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(8080);
  addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (struct sockaddr *) &addr, sizeof(addr)) == -1) {
    perror("bind");
    return 1;
  }

  if (listen(sockfd, MAX_CONNECTIONS) == -1) {
    perror("listen");
    return 1;
  }

  while (1) {
    fd_set read_fds;
    FD_ZERO(&read_fds);
    FD_SET(sockfd, &read_fds);

    for (int i = 0; i < num_connections; i++) {
      FD_SET(connections[i]->sockfd, &read_fds);
    }

    int max_fd = sockfd;
    for (int i = 0; i < num_connections; i++) {
      if (connections[i]->sockfd > max_fd) {
        max_fd = connections[i]->sockfd;
      }
    }

    int select_result = select(max_fd + 1, &read_fds, NULL, NULL, NULL);
    if (select_result == -1) {
      perror("select");
      return 1;
    }

    if (FD_ISSET(sockfd, &read_fds)) {
      int new_sockfd = accept(sockfd, NULL, NULL);
      if (new_sockfd == -1) {
        perror("accept");
        return 1;
      }

      on_connect(new_sockfd);
    }

    for (int i = 0; i < num_connections; i++) {
      if (FD_ISSET(connections[i]->sockfd, &read_fds)) {
        on_read(connections[i]);
      }
    }
  }

  close(sockfd);

  return 0;
}