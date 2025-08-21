//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: excited
// Prepare for a thrilling client-server adventure!

#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// Constants to guide our communication
#define PORT 8888
#define SERVER_IP "127.0.0.1"

// We're on the edge of our seats!
int main() {
  // Our hero, the server
  int server_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (server_socket == -1) {
    perror("Oh no! The server couldn't spread its wings");
    return -1;
  }

  // Let's define where the server hangs out
  struct sockaddr_in server_address;
  memset(&server_address, 0, sizeof(server_address));
  server_address.sin_family = AF_INET;
  server_address.sin_port = htons(PORT);
  server_address.sin_addr.s_addr = inet_addr(SERVER_IP);

  // Now, the server prepares for a grand welcome!
  if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
    perror("Oops! The server couldn't open its door");
    close(server_socket);
    return -1;
  }

  if (listen(server_socket, 3) < 0) {
    perror("Uh-oh! The server can't listen patiently");
    close(server_socket);
    return -1;
  }

  // The server is ready for some action!
  printf("The server is now a listening machine, waiting eagerly for clients to connect!\n");

  // Time for a daring client to step up!
  int client_socket = accept(server_socket, NULL, NULL);
  if (client_socket < 0) {
    perror("Oh dear! The server couldn't shake hands with the client");
    close(server_socket);
    return -1;
  }

  // The server has found a friend!
  printf("Huzzah! A client has joined the adventure!\n");

  // Let the data flow like a river of excitement!
  char buffer[256];
  while (1) {
    memset(buffer, 0, sizeof(buffer));
    recv(client_socket, buffer, sizeof(buffer), 0);

    // The server has something to say!
    printf("The client whispers: %s\n", buffer);

    // Now, the client gets a chance to speak its mind!
    printf("Server, what wise words do you offer?");
    fgets(buffer, sizeof(buffer), stdin);
    send(client_socket, buffer, strlen(buffer), 0);
  }

  // The adventure comes to an end, but the memories will last forever!
  close(server_socket);
  close(client_socket);
  return 0;
}