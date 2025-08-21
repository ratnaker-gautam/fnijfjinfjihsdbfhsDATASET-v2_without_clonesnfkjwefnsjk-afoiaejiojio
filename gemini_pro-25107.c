//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: post-apocalyptic
/// Survive the Rust Belt - A Post-Apocalyptic Web Server

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Socket file descriptor
int sockfd;

// Client socket file descriptor
int clientfd;

// Port number
int port = 80;

// Buffer size
#define BUFSIZE 1024

// Define the scrapper response
char* scrapper_response = "<h1>Greetings from the Rust Belt</h1>\
<p>This is a post-apocalyptic web server, where the strong survive and the weak perish.</p>\
<p>Here you will find all the latest news and updates on the state of the world.</p>\
<p>Stay strong, and keep fighting.</p>";

int main() {
  // Create a socket
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
    perror("socket");
    return EXIT_FAILURE;
  }

  // Set the socket options
  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    return EXIT_FAILURE;
  }

  // Listen for connections
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    return EXIT_FAILURE;
  }

  // Accept connections
  while (1) {
    if ((clientfd = accept(sockfd, NULL, NULL)) == -1) {
      perror("accept");
      continue;
    }

    // Read the request
    char buf[BUFSIZE];
    memset(buf, 0, BUFSIZE);
    if (read(clientfd, buf, BUFSIZE) == -1) {
      perror("read");
      close(clientfd);
      continue;
    }

    // Parse the request
    char *method = strtok(buf, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Handle the request
    if (strcmp(method, "GET") == 0 && strcmp(path, "/") == 0) {
      // Send the response
      char resp[BUFSIZE];
      memset(resp, 0, BUFSIZE);
      sprintf(resp, "HTTP/1.1 200 OK\r\nContent-Length: %zu\r\nContent-Type: text/html\r\n\r\n%s", strlen(scrapper_response), scrapper_response);
      if (write(clientfd, resp, strlen(resp)) == -1) {
        perror("write");
        close(clientfd);
        continue;
      }
    } else {
      // Send a 404 Not Found response
      char resp[BUFSIZE];
      memset(resp, 0, BUFSIZE);
      sprintf(resp, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n");
      if (write(clientfd, resp, strlen(resp)) == -1) {
        perror("write");
        close(clientfd);
        continue;
      }
    }

    // Close the connection
    close(clientfd);
  }

  // Close the socket
  close(sockfd);

  return EXIT_SUCCESS;
}