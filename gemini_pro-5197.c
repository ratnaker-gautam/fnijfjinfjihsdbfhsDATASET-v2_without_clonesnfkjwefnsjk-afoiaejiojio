//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

int main() {
  // Let's pretend we're a server...
  int server_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (server_fd == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Time to set sail and listen for connections...
  struct sockaddr_in server_addr;
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  if (listen(server_fd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Now let's wait for a curious client to knock on our door...
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  int client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &client_addr_len);
  if (client_fd == -1) {
    perror("accept");
    return EXIT_FAILURE;
  }

  // The client has arrived! Let's chat...
  char buffer[1024];
  while (1) {
    // Let's see what the client has to say...
    int bytes_received = recv(client_fd, buffer, sizeof(buffer), 0);
    if (bytes_received == 0) {
      // The client has left the conversation...
      printf("The client has disconnected.\n");
      break;
    } else if (bytes_received == -1) {
      perror("recv");
      return EXIT_FAILURE;
    }

    // Time for us to respond...
    char response[1024];
    sprintf(response, "Hello from the server! You said: %s", buffer);
    int bytes_sent = send(client_fd, response, strlen(response), 0);
    if (bytes_sent == -1) {
      perror("send");
      return EXIT_FAILURE;
    }
  }

  // Time to say goodbye...
  close(client_fd);
  close(server_fd);

  return EXIT_SUCCESS;
}