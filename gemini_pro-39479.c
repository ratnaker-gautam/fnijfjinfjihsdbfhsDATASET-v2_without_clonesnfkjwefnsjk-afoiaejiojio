//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// A simple web server that listens on port 8080 and serves static files
int main() {
  // Create a socket
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("socket");
    exit(1);
  }

  // Bind the socket to port 8080
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(8080);
  if (bind(sock, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
    perror("bind");
    exit(1);
  }

  // Listen for connections
  if (listen(sock, 5) < 0) {
    perror("listen");
    exit(1);
  }

  // Accept connections and serve requests
  while (1) {
    // Accept a connection
    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
      perror("accept");
      continue;
    }

    // Read the request
    char request[1024];
    int n = read(client_sock, request, sizeof(request));
    if (n < 0) {
      perror("read");
      close(client_sock);
      continue;
    }

    // Parse the request
    char *method = strtok(request, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Send a response
    char response[1024];
    if (strcmp(method, "GET") == 0) {
      // Get the file
      char file[1024];
      strcpy(file, path);
      if (strcmp(path, "/") == 0) {
        strcpy(file, "index.html");
      }

      FILE *fp = fopen(file, "r");
      if (fp == NULL) {
        // Send a 404 error
        sprintf(response, "HTTP/1.1 404 Not Found\r\n\r\n<h1>404 Not Found</h1>");
      } else {
        // Send the file
        char buffer[1024];
        while (fgets(buffer, sizeof(buffer), fp) != NULL) {
          strcat(response, buffer);
        }
        fclose(fp);
      }
    } else {
      // Send a 501 error
      sprintf(response, "HTTP/1.1 501 Not Implemented\r\n\r\n<h1>501 Not Implemented</h1>");
    }

    // Send the response
    write(client_sock, response, strlen(response));

    // Close the connection
    close(client_sock);
  }

  // Close the socket
  close(sock);

  return 0;
}