//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_PORT 8080

int main() {
  int socket_fd, new_socket_fd;
  struct sockaddr_in server_address, client_address;
  int addrlen = sizeof(client_address);
  char buffer[1024];

  socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd < 0) {
    perror("socket");
    return -1;
  }

  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_addr.s_addr = htonl(INADDR_ANY);
  server_address.sin_port = htons(SERVER_PORT);

  if (bind(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("bind");
    close(socket_fd);
    return -1;
  }

  if (listen(socket_fd, 5) < 0) {
    perror("listen");
    close(socket_fd);
    return -1;
  }

  while (1) {
    new_socket_fd = accept(socket_fd, (struct sockaddr *)&client_address, &addrlen);
    if (new_socket_fd < 0) {
      perror("accept");
      close(socket_fd);
      return -1;
    }

    memset(buffer, 0, sizeof(buffer));
    int read_bytes = read(new_socket_fd, buffer, sizeof(buffer));
    if (read_bytes < 0) {
      perror("read");
      close(new_socket_fd);
      close(socket_fd);
      return -1;
    }

    printf("Message from client: %s\n", buffer);

    memset(buffer, 0, sizeof(buffer));
    strcpy(buffer, "Thank you for your message!");
    int write_bytes = write(new_socket_fd, buffer, strlen(buffer));
    if (write_bytes < 0) {
      perror("write");
      close(new_socket_fd);
      close(socket_fd);
      return -1;
    }

    close(new_socket_fd);
  }

  close(socket_fd);
  return 0;
}