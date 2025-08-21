//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main()
{
  // Holy smokes! I'm gonna create a chat server!
  int server_fd;
  struct sockaddr_in server_addr;

  // Socket, bind, listen: the holy trinity of server setup!
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("Oh no! Socket creation failed!");
    exit(EXIT_FAILURE);
  }

  memset(&server_addr, '\0', sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  if (bind(server_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
    perror("Bind failed! I'm all tied up!");
    exit(EXIT_FAILURE);
  }

  if (listen(server_fd, 5) == -1) {
    perror("Listen failed! No one's listening to me!");
    exit(EXIT_FAILURE);
  }

  // The server's up and running! Let's wait for connections.
  printf("Chat server up and running on port %d!\n", PORT);
  while (1) {
    int client_fd, addr_len;
    struct sockaddr_in client_addr;

    // Accept incoming connections: the magic handshake!
    addr_len = sizeof(client_addr);
    if ((client_fd = accept(server_fd, (struct sockaddr*)&client_addr, &addr_len)) == -1) {
      perror("Accept failed! I've lost my grip!");
      continue;
    }

    // Fork a child process to handle the client. I'm too busy managing the show!
    pid_t child_pid = fork();
    if (child_pid == 0) {
      close(server_fd);  // Close the server socket for the child.

      // Welcome the new client: a warm hello!
      char welcome_msg[] = "Welcome to the chat server! Type '/exit' to leave.\n";
      send(client_fd, welcome_msg, strlen(welcome_msg), 0);

      // Chat time! Let's keep the conversation flowing.
      char buffer[1024];
      while (1) {
        memset(buffer, '\0', sizeof(buffer));

        // Receive the client's message: what's on their mind?
        int recv_len = recv(client_fd, buffer, sizeof(buffer), 0);
        if (recv_len == -1) {
          perror("Receive failed! It's like my ears are blocked!");
          break;
        } else if (recv_len == 0) {
          // Client has disconnected: tearful goodbyes!
          printf("Client disconnected.\n");
          break;
        }

        // Process the client's message: are they saying goodbye?
        if (strncmp(buffer, "/exit", 5) == 0) {
          // It's farewell time: a bittersweet goodbye!
          char exit_msg[] = "Goodbye! It's been a pleasure chatting.\n";
          send(client_fd, exit_msg, strlen(exit_msg), 0);
          break;
        }

        // Echo back the client's message: I'm a good listener!
        send(client_fd, buffer, strlen(buffer), 0);
      }

      // Clean up after the client: it's a messy breakup!
      close(client_fd);
      exit(EXIT_SUCCESS);
    } else {
      // I'm the server, so I close the client socket for myself.
      close(client_fd);
    }
  }

  // Server shutdown: time to say our goodbyes!
  close(server_fd);
  return EXIT_SUCCESS;
}