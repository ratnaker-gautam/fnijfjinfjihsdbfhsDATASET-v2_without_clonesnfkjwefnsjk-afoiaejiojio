//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

int main() {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket failed");
    return 1;
  }

  struct sockaddr_in server_addr = {
    .sin_family = AF_INET,
    .sin_port = htons(1234),
    .sin_addr.s_addr = INADDR_ANY
  };

  if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("bind failed");
    return 1;
  }

  if (listen(sock, 5) < 0) {
    perror("listen failed");
    return 1;
  }

  printf("Listening for incoming connections...\n");

  int client_sock = accept(sock, NULL, NULL);
  if (client_sock < 0) {
    perror("accept failed");
    return 1;
  }

  char buffer[1024];
  int bytes_read = recv(client_sock, buffer, 1024, 0);
  if (bytes_read < 0) {
    perror("recv failed");
    return 1;
  }

  printf("Received message: %s\n", buffer);

  int port = ntohs(inet_pton(AF_INET, buffer, &server_addr.sin_port));
  if (port < 0 || port > PORT_RANGE) {
    fprintf(stderr, "Invalid port number: %d\n", port);
    return 1;
  }

  printf("Connection from %s on port %d\n", inet_ntoa(server_addr.sin_addr), port);

  char *command = " Nice try, but you're not gonna get away with this!";
  send(client_sock, command, strlen(command), 0);

  close(client_sock);
  return 0;
}