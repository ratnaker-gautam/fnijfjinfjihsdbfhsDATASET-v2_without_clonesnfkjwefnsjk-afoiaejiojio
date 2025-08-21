//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

// Our fair Verona
#define PORT 80
#define BUF_SIZE 1024

// Romeo: the proxy that listens for Juliet's requests
void romeo(int listen_fd) {
  while (1) {
    // Accept Juliet's request
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int client_fd = accept(listen_fd, (struct sockaddr *) &client_addr, &client_addr_len);
    if (client_fd == -1) {
      perror("Romeo: accept");
      continue;
    }

    // Read Juliet's request
    char buf[BUF_SIZE];
    int n = recv(client_fd, buf, BUF_SIZE, 0);
    if (n == -1) {
      perror("Romeo: recv");
      close(client_fd);
      continue;
    }

    // Juliet wants to speak to Mercutio?
    char *host = strtok(buf, "\r\n");
    if (host == NULL) {
      close(client_fd);
      continue;
    }
    host = strtok(NULL, "\r\n");
    if (host == NULL) {
      close(client_fd);
      continue;
    }

    // Find Mercutio's address
    struct hostent *he = gethostbyname(host);
    if (he == NULL) {
      close(client_fd);
      continue;
    }

    // Connect to Mercutio
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr = *((struct in_addr *) he->h_addr);
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
      perror("Romeo: socket");
      close(client_fd);
      continue;
    }
    if (connect(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == -1) {
      perror("Romeo: connect");
      close(client_fd);
      close(server_fd);
      continue;
    }

    // Juliet, Romeo, and Mercutio can now talk
    while (1) {
      // Romeo to Mercutio
      n = recv(client_fd, buf, BUF_SIZE, 0);
      if (n == -1) {
        perror("Romeo: recv");
        break;
      } else if (n == 0) {
        break;
      }
      if (send(server_fd, buf, n, 0) == -1) {
        perror("Romeo: send");
        break;
      }

      // Mercutio to Romeo
      n = recv(server_fd, buf, BUF_SIZE, 0);
      if (n == -1) {
        perror("Romeo: recv");
        break;
      } else if (n == 0) {
        break;
      }
      if (send(client_fd, buf, n, 0) == -1) {
        perror("Romeo: send");
        break;
      }
    }

    // The conversation is over
    close(client_fd);
    close(server_fd);
  }
}

// Juliet: the client that sends requests to Romeo
void juliet(char *host, char *path) {
  // Connect to Romeo
  struct sockaddr_in romeo_addr;
  memset(&romeo_addr, 0, sizeof(romeo_addr));
  romeo_addr.sin_family = AF_INET;
  romeo_addr.sin_port = htons(PORT);
  romeo_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  int romeo_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (romeo_fd == -1) {
    perror("Juliet: socket");
    exit(1);
  }
  if (connect(romeo_fd, (struct sockaddr *) &romeo_addr, sizeof(romeo_addr)) == -1) {
    perror("Juliet: connect");
    exit(1);
  }

  // Send Romeo a request
  char buf[BUF_SIZE];
  sprintf(buf, "GET %s HTTP/1.1\r\nHost: %s\r\n\r\n", path, host);
  if (send(romeo_fd, buf, strlen(buf), 0) == -1) {
    perror("Juliet: send");
    exit(1);
  }

  // Receive Romeo's response
  while (1) {
    int n = recv(romeo_fd, buf, BUF_SIZE, 0);
    if (n == -1) {
      perror("Juliet: recv");
      exit(1);
    } else if (n == 0) {
      break;
    }
    printf("%s", buf);
  }

  // The conversation is over
  close(romeo_fd);
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    fprintf(stderr, "Usage: %s <romeo_ip> <juliet_ip> <path>\n", argv[0]);
    return 1;
  }

  // Romeo, start listening for Juliet
  int listen_fd = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_fd == -1) {
    perror("Romeo: socket");
    return 1;
  }
  struct sockaddr_in listen_addr;
  memset(&listen_addr, 0, sizeof(listen_addr));
  listen_addr.sin_family = AF_INET;
  listen_addr.sin_port = htons(PORT);
  listen_addr.sin_addr.s_addr = inet_addr(argv[1]);
  if (bind(listen_fd, (struct sockaddr *) &listen_addr, sizeof(listen_addr)) == -1) {
    perror("Romeo: bind");
    return 1;
  }
  if (listen(listen_fd, 5) == -1) {
    perror("Romeo: listen");
    return 1;
  }

  // Juliet, start talking to Romeo
  juliet(argv[2], argv[3]);

  // The play is over
  close(listen_fd);
  return 0;
}