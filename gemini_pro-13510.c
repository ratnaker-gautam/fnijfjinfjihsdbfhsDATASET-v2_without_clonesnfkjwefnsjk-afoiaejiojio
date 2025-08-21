//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define PORT 8080
#define BUF_SIZE 1024

int main() {
  // Create a socket
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(EXIT_FAILURE);
  }

  // Set the socket options
  int opt = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    exit(EXIT_FAILURE);
  }

  // Bind the socket to the address and port
  struct sockaddr_in servaddr;
  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(PORT);
  if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    exit(EXIT_FAILURE);
  }

  // Listen for connections
  if (listen(sockfd, 5) < 0) {
    perror("listen");
    exit(EXIT_FAILURE);
  }

  // Accept connections and handle requests
  while (1) {
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
    if (connfd < 0) {
      perror("accept");
      continue;
    }

    // Read the request
    char buf[BUF_SIZE];
    int nread = read(connfd, buf, sizeof(buf));
    if (nread < 0) {
      perror("read");
      close(connfd);
      continue;
    }

    // Parse the request
    char *method = strtok(buf, " ");
    char *path = strtok(NULL, " ");
    char *version = strtok(NULL, "\r\n");

    // Check if the request is valid
    if (strcmp(method, "GET") != 0 || strcmp(version, "HTTP/1.1") != 0) {
      // Send a 400 Bad Request response
      char response[] = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n";
      write(connfd, response, strlen(response));
      close(connfd);
      continue;
    }

    // Get the file size
    struct stat st;
    if (stat(path, &st) < 0) {
      // Send a 404 Not Found response
      char response[] = "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n";
      write(connfd, response, strlen(response));
      close(connfd);
      continue;
    }

    // Send the response
    char response[] = "HTTP/1.1 200 OK\r\nContent-Length: %ld\r\nContent-Type: text/html\r\n\r\n";
    char content[st.st_size];
    int fd = open(path, O_RDONLY);
    if (fd < 0) {
      // Send a 500 Internal Server Error response
      char response[] = "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 0\r\n\r\n";
      write(connfd, response, strlen(response));
      close(connfd);
      continue;
    }
    read(fd, content, st.st_size);
    close(fd);
    sprintf(response, response, st.st_size);
    write(connfd, response, strlen(response));
    write(connfd, content, st.st_size);
    close(connfd);
  }

  // Close the socket
  close(sockfd);
  return 0;
}