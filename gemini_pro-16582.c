//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080

char *response;
int sockfd;

void surreal_web_server() {
  int newsockfd;
  int addrlen;
  char buffer[1024];

  struct sockaddr_in serv_addr, cli_addr;

  // Create a TCP socket
  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("Error creating socket");
    exit(1);
  }

  // Configure the server address
  memset(&serv_addr, 0, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  // Bind the socket to the server address
  if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    perror("Error binding socket");
    exit(1);
  }

  // Listen for incoming connections
  listen(sockfd, 5);

  // Loop forever, accepting and servicing connections
  while (1) {
    // Accept a connection
    addrlen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &addrlen);
    if (newsockfd < 0) {
      perror("Error accepting connection");
      exit(1);
    }

    // Read the request
    memset(buffer, 0, sizeof(buffer));
    int n = read(newsockfd, buffer, sizeof(buffer) - 1);
    if (n < 0) {
      perror("Error reading request");
      exit(1);
    }

    // Parse the request
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *protocol = strtok(NULL, " ");

    if (strcmp(method, "GET") != 0) {
      // Send a 405 Method Not Allowed response
      response = "HTTP/1.1 405 Method Not Allowed\r\nContent-Type: text/plain\r\nContent-Length: 0\r\n\r\n";
      write(newsockfd, response, strlen(response));
      close(newsockfd);
      continue;
    }

    if (strcmp(path, "/") == 0) {
      // Send a 200 OK response with the homepage
      response = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: 11\r\n\r\n<h1>Hello!</h1>";
    } else {
      // Send a 404 Not Found response
      response = "HTTP/1.1 404 Not Found\r\nContent-Type: text/plain\r\nContent-Length: 0\r\n\r\n";
    }

    // Send the response
    write(newsockfd, response, strlen(response));

    // Close the connection
    close(newsockfd);
  }
}

int main() {
  surreal_web_server();
  return 0;
}