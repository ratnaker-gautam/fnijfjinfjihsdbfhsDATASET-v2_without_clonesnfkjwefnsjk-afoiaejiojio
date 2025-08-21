//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define HTTP_PORT 80
#define MAX_CONNECTIONS 50
#define MAX_REQUEST_SIZE 1000

// Simplified HTTP parser, only supports GET and HEAD methods.
int parse_request(char *request, int *method, char **uri) {
  char *method_start = request;
  char *uri_start = strchr(request, ' ');
  if (!uri_start) {
    return -1; // Invalid request
  }
  *uri_start++ = '\0';
  char *space = strchr(uri_start, ' ');
  if (!space) {
    return -1; // Invalid request
  }
  *space++ = '\0';
  if (!strcmp(method_start, "GET") || !strcmp(method_start, "HEAD")) {
    *method = !strcmp(method_start, "GET") ? 0 : 1;
    *uri = uri_start;
    return 0;
  }
  return -1; // Invalid method
}

// Simplified HTTP response generator.
void generate_response(int method, char *uri, char **response, int *response_size) {
  char *body = "<html><head><title>Simple Web Server</title></head><body><h1>Welcome to the Simple Web Server!</h1></body></html>";
  int body_size = strlen(body);
  char *header = NULL;
  int header_size = 0;
  if (!method) { // GET request
    header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n";
    header_size = snprintf(NULL, 0, header, body_size);
    *response = malloc(header_size + body_size);
    memcpy(*response, header, header_size);
    memcpy(*response + header_size, body, body_size);
    *response_size = header_size + body_size;
  } else { // HEAD request
    header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n";
    header_size = snprintf(NULL, 0, header, body_size);
    *response = malloc(header_size);
    memcpy(*response, header, header_size);
    *response_size = header_size;
  }
}

int main(int argc, char **argv) {
  int listenfd, connfd;
  struct sockaddr_in servaddr, cliaddr;
  socklen_t clilen;
  int opt = 1;

  listenfd = socket(AF_INET, SOCK_STREAM, 0);
  if (listenfd < 0) {
    perror("socket");
    return -1;
  }

  if (setsockopt(listenfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
    perror("setsockopt");
    close(listenfd);
    return -1;
  }

  memset(&servaddr, 0, sizeof(servaddr));
  servaddr.sin_family = AF_INET;
  servaddr.sin_addr.s_addr = INADDR_ANY;
  servaddr.sin_port = htons(HTTP_PORT);

  if (bind(listenfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
    perror("bind");
    close(listenfd);
    return -1;
  }

  if (listen(listenfd, MAX_CONNECTIONS) < 0) {
    perror("listen");
    close(listenfd);
    return -1;
  }

  printf("Simple Web Server listening on port %d.\n", HTTP_PORT);

  while (1) {
    clilen = sizeof(cliaddr);
    connfd = accept(listenfd, (struct sockaddr *)&cliaddr, &clilen);
    if (connfd < 0) {
      perror("accept");
      close(listenfd);
      return -1;
    }

    char request[MAX_REQUEST_SIZE] = {0};
    read(connfd, request, MAX_REQUEST_SIZE - 1);

    int method = -1;
    char *uri = NULL;
    if (parse_request(request, &method, &uri) < 0) {
      printf("Invalid request from %s:%d.\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));
      close(connfd);
      continue;
    }

    char *response = NULL;
    int response_size = 0;
    generate_response(method, uri, &response, &response_size);

    write(connfd, response, response_size);
    free(response);

    printf("Responded to request from %s:%d.\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    close(connfd);
  }

  close(listenfd);
  return 0;
}