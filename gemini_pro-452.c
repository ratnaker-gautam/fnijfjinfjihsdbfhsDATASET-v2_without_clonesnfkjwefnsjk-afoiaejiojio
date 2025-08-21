//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
  int server_fd, client_fd, valread;
  struct sockaddr_in server_addr, client_addr;
  int addrlen = sizeof(client_addr);
  char buffer[1024] = {0};

  // Creating the server socket.
  if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
    perror("Socket creation failed");
    exit(EXIT_FAILURE);
  }

  // Setting up the server address.
  server_addr.sin_family = AF_INET;
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_port = htons(PORT);

  // Binding the socket to the server address.
  if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
    perror("Socket binding failed");
    exit(EXIT_FAILURE);
  }

  // Listening for incoming connections.
  if (listen(server_fd, 3) < 0) {
    perror("Socket listening failed");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // Accepting incoming connections.
    if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t *)&addrlen)) < 0) {
      perror("Socket accept failed");
      exit(EXIT_FAILURE);
    }

    // Reading the HTTP request from the client.
    valread = read(client_fd, buffer, 1024);
    if (valread < 0) {
      perror("Socket read failed");
      exit(EXIT_FAILURE);
    }

    // Parsing the HTTP request.
    char *method = strtok(buffer, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Checking if the request is valid.
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
      // Sending a 400 Bad Request response to the client.
      char *response_400 = "HTTP/1.1 400 Bad Request\r\n\r\n";
      send(client_fd, response_400, strlen(response_400), 0);
    } else {
      // Checking if the path is valid.
      if (strcmp(path, "/") == 0) {
        path = "/index.html";
      }

      // Opening the file corresponding to the path.
      FILE *file = fopen(path, "r");
      if (file == NULL) {
        // Sending a 404 Not Found response to the client.
        char *response_404 = "HTTP/1.1 404 Not Found\r\n\r\n";
        send(client_fd, response_404, strlen(response_404), 0);
      } else {
        // Reading the contents of the file.
        char *content;
        long content_length = getdelim(&content, NULL, '\0', file);
        if (content_length < 0) {
          // Sending a 500 Internal Server Error response to the client.
          char *response_500 = "HTTP/1.1 500 Internal Server Error\r\n\r\n";
          send(client_fd, response_500, strlen(response_500), 0);
        } else {
          // Sending a 200 OK response to the client.
          char *response_200 = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: ";
          char *content_length_str = malloc(10);
          sprintf(content_length_str, "%ld", content_length);
          char *new_line = "\r\n\r\n";
          char *response = malloc(strlen(response_200) + strlen(content_length_str) + strlen(new_line) + content_length);
          strcpy(response, response_200);
          strcpy(response + strlen(response_200), content_length_str);
          strcpy(response + strlen(response_200) + strlen(content_length_str), new_line);
          strcpy(response + strlen(response_200) + strlen(content_length_str) + strlen(new_line), content);
          send(client_fd, response, strlen(response), 0);
          free(response);
          free(content_length_str);
          fclose(file);
        }
      }
    }
    close(client_fd);
  }
  return 0;
}