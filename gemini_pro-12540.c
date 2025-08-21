//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

// Maximum length of a request line (e.g. "GET /index.html HTTP/1.1")
#define REQUEST_LINE_MAX_LEN 1024

// Maximum length of a request header line (e.g. "Host: www.example.com")
#define HEADER_LINE_MAX_LEN 1024

// Maximum number of request header lines
#define MAX_HEADER_LINES 100

// Maximum size of a request body (e.g. the data in a POST request)
#define REQUEST_BODY_MAX_SIZE 1024 * 1024

// Maximum size of a response (e.g. the HTML of a web page)
#define RESPONSE_MAX_SIZE 1024 * 1024

// Port number to listen on
#define PORT 8080

// Create a socket and bind it to the specified port
int create_and_bind_socket(int port) {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(port);

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  return sockfd;
}

// Listen for incoming connections on the specified socket
void listen_for_connections(int sockfd) {
  if (listen(sockfd, 5) == -1) {
    perror("listen");
    exit(1);
  }
}

// Accept an incoming connection and return the new socket
int accept_connection(int sockfd) {
  int newsockfd = accept(sockfd, NULL, NULL);
  if (newsockfd == -1) {
    perror("accept");
    exit(1);
  }

  return newsockfd;
}

// Read a request from the specified socket
char *read_request(int sockfd) {
  char *request = malloc(REQUEST_LINE_MAX_LEN + MAX_HEADER_LINES * HEADER_LINE_MAX_LEN + REQUEST_BODY_MAX_SIZE + 1);
  if (request == NULL) {
    perror("malloc");
    exit(1);
  }

  int bytes_read = read(sockfd, request, REQUEST_LINE_MAX_LEN + MAX_HEADER_LINES * HEADER_LINE_MAX_LEN + REQUEST_BODY_MAX_SIZE);
  if (bytes_read == -1) {
    perror("read");
    exit(1);
  }

  request[bytes_read] = '\0';

  return request;
}

// Parse the request and return the URL
char *parse_url(char *request) {
  char *url = strstr(request, " ");
  if (url == NULL) {
    return NULL;
  }

  *url = '\0';
  url++;

  return url;
}

// Forward the request to the specified URL
char *forward_request(char *url, char *request) {
  // Parse the URL and create a socket to the target host
  char *host = strtok(url, ":");
  int port = atoi(strtok(NULL, ":"));

  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  struct sockaddr_in addr;
  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = inet_addr(host);
  addr.sin_port = htons(port);

  if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("connect");
    exit(1);
  }

  // Send the request to the target host
  int bytes_sent = send(sockfd, request, strlen(request), 0);
  if (bytes_sent == -1) {
    perror("send");
    exit(1);
  }

  // Receive the response from the target host
  char *response = malloc(RESPONSE_MAX_SIZE + 1);
  if (response == NULL) {
    perror("malloc");
    exit(1);
  }

  int bytes_received = recv(sockfd, response, RESPONSE_MAX_SIZE, 0);
  if (bytes_received == -1) {
    perror("recv");
    exit(1);
  }

  response[bytes_received] = '\0';

  // Close the socket to the target host
  close(sockfd);

  return response;
}

// Send the response to the client
void send_response(int sockfd, char *response) {
  int bytes_sent = send(sockfd, response, strlen(response), 0);
  if (bytes_sent == -1) {
    perror("send");
    exit(1);
  }
}

// Close the specified socket
void close_socket(int sockfd) {
  close(sockfd);
}

int main() {
  // Create a socket and bind it to the specified port
  int sockfd = create_and_bind_socket(PORT);

  // Listen for incoming connections on the specified socket
  listen_for_connections(sockfd);

  while (1) {
    // Accept an incoming connection
    int newsockfd = accept_connection(sockfd);

    // Read a request from the client
    char *request = read_request(newsockfd);

    // Parse the request and get the URL
    char *url = parse_url(request);

    // Forward the request to the specified URL
    char *response = forward_request(url, request);

    // Send the response to the client
    send_response(newsockfd, response);

    // Close the socket to the client
    close_socket(newsockfd);
  }

  // Close the socket to the server
  close_socket(sockfd);

  return 0;
}