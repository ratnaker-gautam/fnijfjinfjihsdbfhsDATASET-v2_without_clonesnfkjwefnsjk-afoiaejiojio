//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

// curious about what an echo server is? let's create one
int main() {
  // creating an ipv4 socket for communication
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);

  // what if we couldn't create the socket? let's handle that
  if (sockfd == -1) {
    perror("socket creation failed!");
    exit(EXIT_FAILURE);
  }

  // now for the server address, we'll use our local address and an arbitrary port
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_port = htons(8080); // using port 8080 for our echo server
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY); // binding to all available interfaces

  // let's bind our socket to the server address
  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
    perror("socket bind failed!");
    exit(EXIT_FAILURE);
  }

  // time to listen for incoming connections, with a backlog of 5 pending connections
  if (listen(sockfd, 5) == -1) {
    perror("socket listen failed!");
    exit(EXIT_FAILURE);
  }

  // now let's eagerly wait for a client to connect
  struct sockaddr_in client_addr;
  socklen_t client_addr_len = sizeof(client_addr);
  int client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);

  // hey, a client connected! let's handle the connection
  if (client_sockfd == -1) {
    perror("accept failed!");
    exit(EXIT_FAILURE);
  }

  // we'll use a buffer to receive messages from the client
  char buffer[1024];
  memset(buffer, 0, sizeof(buffer));

  // as long as the client is sending messages...
  while (1) {
    // let's read the message sent by the client
    ssize_t bytes_received = recv(client_sockfd, buffer, sizeof(buffer), 0);

    // what if the client closed the connection?
    if (bytes_received == 0) {
      printf("client closed the connection!\n");
      break;
    } else if (bytes_received == -1) {
      perror("recv failed!");
      exit(EXIT_FAILURE);
    }

    // we received a message! let's echo it back to the client
    if (send(client_sockfd, buffer, bytes_received, 0) == -1) {
      perror("send failed!");
      exit(EXIT_FAILURE);
    }
  }

  // we're done with the client, let's clean up and close the connection
  close(client_sockfd);

  // and finally, we can close our server socket
  close(sockfd);

  return 0;
}