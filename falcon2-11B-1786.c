//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: complete
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
  int socket_fd, n;
  struct sockaddr_in server_addr;
  struct sockaddr_in client_addr;
  int client_fd;
  char buffer[1024];
  char command[1024];
  char response[1024];
  char* hostname = "localhost";
  int port = 5000;

  socket_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (socket_fd < 0) {
    printf("ERROR: Could not create socket\n");
    return 1;
  }

  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(port);

  if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    printf("ERROR: Could not bind socket\n");
    return 1;
  }

  if (listen(socket_fd, 5) < 0) {
    printf("ERROR: Could not listen on socket\n");
    return 1;
  }

  while (1) {
    client_fd = accept(socket_fd, (struct sockaddr *)&client_addr, &n);
    if (client_fd < 0) {
      printf("ERROR: Could not accept connection\n");
      return 1;
    }

    printf("Connected to %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
    read(client_fd, buffer, sizeof(buffer));
    printf("Received: %s\n", buffer);
    sscanf(buffer, "%s %s", command, response);

    if (strcmp(command, "ON") == 0) {
      printf("Turning ON lights...\n");
      send(client_fd, "Lights are ON", strlen("Lights are ON"), 0);
    } else if (strcmp(command, "OFF") == 0) {
      printf("Turning OFF lights...\n");
      send(client_fd, "Lights are OFF", strlen("Lights are OFF"), 0);
    } else if (strcmp(command, "STATUS") == 0) {
      printf("Current light status: %s\n", response);
    } else {
      printf("Invalid command\n");
    }

    close(client_fd);
  }

  close(socket_fd);
  return 0;
}