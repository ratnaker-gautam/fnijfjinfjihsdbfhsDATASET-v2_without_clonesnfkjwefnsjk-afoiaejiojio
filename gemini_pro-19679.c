//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

// Function to send an error response
int send_error(int sockfd) {
  char *error_response = "HTTP/1.1 500 Internal Server Error\r\n\r\n";
  return send(sockfd, error_response, strlen(error_response), 0);
}

// Function to send a success response
int send_success(int sockfd) {
  char *success_response = "HTTP/1.1 200 OK\r\n\r\nHello, world!\n";
  return send(sockfd, success_response, strlen(success_response), 0);
}

int main() {
  // Welcome to the most amazing web server in the history of the universe!
  printf("Prepare yourself for the ultimate web browsing experience...\n");

  // Step 1: Let's create a socket that will listen for incoming connections
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("Oops, something went wrong while creating the socket");
    return EXIT_FAILURE;
  }
  printf("Woohoo! We've got a socket that's ready to rock!\n");

  // Step 2: Let's set up the address and port that we want to listen on
  struct sockaddr_in server_addr;
  memset(&server_addr, 0, sizeof(server_addr));
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Step 3: Bind the socket to the address and port
  int bind_status = bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
  if (bind_status == -1) {
    perror("Darn it! We couldn't bind the socket");
    return EXIT_FAILURE;
  }
  printf("Yay! We've successfully bound our socket. Let the show begin!\n");

  // Step 4: Let's tell the socket to start listening for connections
  int listen_status = listen(sockfd, 5);
  if (listen_status == -1) {
    perror("Uh-oh! We've hit a snag while trying to listen for connections");
    return EXIT_FAILURE;
  }
  printf("Get ready, folks! We're now listening for those juicy connections...\n");

  // Step 5: Let's start the infinite loop to handle incoming connections
  while (1) {
    // Step 5.1: Accept an incoming connection
    int client_sockfd;
    struct sockaddr_in client_addr;
    socklen_t client_addr_size = sizeof(client_addr);
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_size);
    if (client_sockfd == -1) {
      perror("Oops, we've encountered a problem while accepting a connection");
      continue;
    }
    printf("Hooray! We've got a new connection from %s:%d!\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

    // Step 5.2: Receive data from the client
    char buf[MAX_BUF_SIZE];
    int recv_status = recv(client_sockfd, buf, MAX_BUF_SIZE, 0);
    if (recv_status == -1) {
      perror("Oh no! We've got an error while receiving data from the client");
      send_error(client_sockfd);
      continue;
    } else if (recv_status == 0) {
      printf("The client has gracefully disconnected. See ya later!\n");
      continue;
    }
    printf("Check this out! The client sent us this message:\n%s\n", buf);

    // Step 5.3: Send a response to the client
    int response_status;
    if (strcmp(buf, "GET / HTTP/1.1\r\n") == 0) {
      response_status = send_success(client_sockfd);
    } else {
      response_status = send_error(client_sockfd);
    }
    if (response_status == -1) {
      perror("Oops, we've got an issue while sending the response");
      continue;
    }

    // Step 5.4: Close the client socket
    close(client_sockfd);
  }

  // Step 6: Close the server socket
  close(sockfd);

  // The End: Thank you for joining us on this incredible journey. May your web browsing experience be filled with joy and laughter!
  printf("Whoa there! We're shutting down the server. Thanks for visiting!\n");

  return EXIT_SUCCESS;
}