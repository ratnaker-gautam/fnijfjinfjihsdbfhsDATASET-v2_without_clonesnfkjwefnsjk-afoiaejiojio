//Falcon2-11B DATASET v1.0 Category: Internet Speed Test Application ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <sys/wait.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10
#define TIMEOUT 5

int main(int argc, char *argv[]) {
  int sockfd, new_sockfd, valread, num_connections = 0;
  struct sockaddr_in serv_addr, cli_addr;
  struct hostent *server;
  struct timeval timeout;
  char buffer[MAX_BUFFER_SIZE];
  char *command;
  int ret;

  // Set up the server socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("ERROR opening socket");
    exit(EXIT_FAILURE);
  }

  // Set up the server address struct
  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
    perror("ERROR on binding");
    exit(EXIT_FAILURE);
  }

  // Start listening for connections
  if (listen(sockfd, MAX_CONNECTIONS) == -1) {
    perror("ERROR on listen");
    exit(EXIT_FAILURE);
  }

  printf("Server is listening on port %d...\n", PORT);

  // Main loop
  while (1) {
    // Accept a new connection
    if ((new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &serv_addr)) == -1) {
      perror("ERROR on accept");
      exit(EXIT_FAILURE);
    }

    // Set up the timeout
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;

    // Get the client's command
    ret = read(new_sockfd, buffer, MAX_BUFFER_SIZE);
    if (ret <= 0) {
      perror("ERROR reading from socket");
      exit(EXIT_FAILURE);
    }

    // Process the command
    command = strtok(buffer, " ");
    switch (command[0]) {
      case 'l':
        printf("Connected clients: %d\n", num_connections);
        break;
      case 'q':
        close(new_sockfd);
        num_connections--;
        break;
      case 'c':
        char *client_name;
        ret = read(new_sockfd, buffer, MAX_BUFFER_SIZE);
        if (ret <= 0) {
          perror("ERROR reading from socket");
          exit(EXIT_FAILURE);
        }
        client_name = strtok(buffer, " ");
        printf("New client %s has connected\n", client_name);
        break;
      case 'r':
        ret = read(new_sockfd, buffer, MAX_BUFFER_SIZE);
        if (ret <= 0) {
          perror("ERROR reading from socket");
          exit(EXIT_FAILURE);
        }
        printf("Received message from %s: %s\n", client_name, buffer);
        break;
      case's':
        ret = read(new_sockfd, buffer, MAX_BUFFER_SIZE);
        if (ret <= 0) {
          perror("ERROR reading from socket");
          exit(EXIT_FAILURE);
        }
        printf("Sent message to %s: %s\n", client_name, buffer);
        ret = write(new_sockfd, buffer, strlen(buffer));
        if (ret <= 0) {
          perror("ERROR writing to socket");
          exit(EXIT_FAILURE);
        }
        break;
      case 't':
        ret = write(new_sockfd, "Test message\n", strlen("Test message\n"));
        if (ret <= 0) {
          perror("ERROR writing to socket");
          exit(EXIT_FAILURE);
        }
        break;
      case 'e':
        close(new_sockfd);
        exit(EXIT_SUCCESS);
      default:
        printf("Invalid command\n");
        break;
    }
  }

  return 0;
}