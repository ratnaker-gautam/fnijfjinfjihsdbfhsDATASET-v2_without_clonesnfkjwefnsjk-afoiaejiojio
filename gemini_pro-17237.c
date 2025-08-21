//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MY_PORT 8080
#define MAX_CONNECTIONS 5

char *get_request_line(char *request) {
  char *crlf = strstr(request, "\r\n");
  if (crlf) {
    *crlf = '\0';
  }
  return request;
}

char *get_request_method(char *request_line) {
  char *space = strchr(request_line, ' ');
  if (space) {
    *space = '\0';
  }
  return request_line;
}

char *get_request_path(char *request_line) {
  char *space = strchr(request_line, ' ');
  if (space) {
    return space + 1;
  }
  return NULL;
}

char *get_request_protocol(char *request_line) {
  char *crlf = strstr(request_line, "\r\n");
  if (crlf) {
    return crlf + 2;
  }
  return NULL;
}

char *get_response_body(char *path) {
  FILE *fp = fopen(path, "r");
  if (fp) {
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    char *body = malloc(size + 1);
    fread(body, 1, size, fp);
    body[size] = '\0';

    fclose(fp);
    return body;
  } else {
    return "404 Not Found";
  }
}

char *get_response_header(char *protocol, int status_code, char *body) {
  long size = strlen(body);
  char *header = malloc(1024);
  snprintf(header, 1024, "%s %d OK\r\n"
                          "Content-Length: %ld\r\n"
                          "Content-Type: text/html\r\n"
                          "\r\n",
           protocol, status_code, size);
  return header;
}

char *get_response(char *request) {
  char *request_line = get_request_line(request);
  char *method = get_request_method(request_line);
  char *path = get_request_path(request_line);
  char *protocol = get_request_protocol(request_line);

  printf("Request: %s %s %s\n", method, path, protocol);

  char *body = get_response_body(path);
  char *header = get_response_header(protocol, 200, body);

  char *response = malloc(1024 + strlen(body));
  snprintf(response, 1024 + strlen(body), "%s%s", header, body);
  free(header);
  free(body);

  return response;
}

int main() {
  int sockfd = socket(AF_INET, SOCK_STREAM, 0);
  struct sockaddr_in addr;
  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = htons(MY_PORT);
  bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));
  listen(sockfd, MAX_CONNECTIONS);

  while (1) {
    int connfd = accept(sockfd, NULL, NULL);
    if (connfd < 0) {
      perror("accept");
      continue;
    }

    char request[1024];
    int n = read(connfd, request, 1023);
    if (n < 0) {
      perror("read");
      close(connfd);
      continue;
    }
    request[n] = '\0';

    char *response = get_response(request);
    write(connfd, response, strlen(response));
    free(response);

    close(connfd);
  }

  close(sockfd);

  return 0;
}