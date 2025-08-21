//MISTRAL-7B DATASET v1.0 Category: Intrusion detection system ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER 1024
#define PORT 8080

int main() {
  int server_fd, new_socket, valread;
  struct sockaddr_in address;
  int opt = 1;
  int addrlen = sizeof(address);
  char buffer[MAX_BUFFER] = {0};
  char *message = "Oh no! A troll has tried to enter the magical forest of LOL!";

  // Creating socket file descriptor
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("socket failed");
    exit(EXIT_FAILURE);
  }

  // Setting up the address structure
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = INADDR_ANY;
  address.sin_port = PORT;

  // Forcefully attaching socket to the port
  if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
    perror("bind failed");
    exit(EXIT_FAILURE);
  }

  // Listening for connections
  if (listen(server_fd, 3) < 0) {
    perror("listen failed");
    exit(EXIT_FAILURE);
  }

  printf("%s\n", "The wise old owl of LOL is now waiting for mischievous intruders...");

  while (1) {
    // Accepting new connection
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
      perror("accept failed");
      exit(EXIT_FAILURE);
    }

    printf("%s\n", "Oh dear! A new visitor has arrived in the magical forest of LOL!");

    // Reading the message from client
    valread = read(new_socket, buffer, MAX_BUFFER);

    // Amusing intrusion detection
    if (strstr(buffer, "evil troll") != NULL) {
      send(new_socket, message, strlen(message), 0);
      printf("%s\n", "The wise old owl of LOL has detected an evil troll and sent a warning message!");
      close(new_socket);
    } else {
      printf("%s\n", "The wise old owl of LOL has welcomed the new visitor into the magical forest of LOL!");
      send(new_socket, "Welcome to the magical forest of LOL!\n", strlen("Welcome to the magical forest of LOL!\n"), 0);
    }
  }

  return 0;
}