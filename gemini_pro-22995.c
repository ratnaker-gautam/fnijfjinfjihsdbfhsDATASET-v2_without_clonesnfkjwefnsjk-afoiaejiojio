//GEMINI-pro DATASET v1.0 Category: Simple HTTP Proxy ; Style: happy
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main() {
  int proxy_port = 8080; // Our bustling proxy port
  int listen_sock, client_sock;
  struct sockaddr_in proxy_addr, client_addr;
  socklen_t client_addr_len = sizeof(client_addr);

  puts("Welcome to our cheerful HTTP proxy!");
  puts("We'll be your happy middleman to the webby world.");

  listen_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (listen_sock < 0) { sock_error("socket"); }

  memset(&proxy_addr, 0, sizeof(proxy_addr));
  proxy_addr.sin_family = AF_INET;
  proxy_addr.sin_addr.s_addr = INADDR_ANY;
  proxy_addr.sin_port = htons(proxy_port);

  if (bind(listen_sock, (struct sockaddr *)&proxy_addr, sizeof(proxy_addr)) < 0) { sock_error("bind"); }

  if (listen(listen_sock, 5) < 0) { sock_error("listen"); }

  puts("Listening for our first web adventurer!");

  while (1) {
    client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sock < 0) { sock_error("accept"); }

    puts("Huzzah! A web wanderer has arrived!");

    handle_client(client_sock);
  }

  close(listen_sock);
  return 0;
}

void handle_client(int client_sock) {
  char buffer[BUFFER_SIZE];
  char *host;
  char *path;
  char *request;

  recv(client_sock, buffer, BUFFER_SIZE, 0);

  printf("Request: %s", buffer);

  parse_request(buffer, &host, &path, &request);

  forward_request(host, path, request, client_sock);

  recv(client_sock, buffer, BUFFER_SIZE, 0);

  printf("Response: %s", buffer);

  send(client_sock, buffer, strlen(buffer), 0);

  close(client_sock);
}

void parse_request(char *buffer, char **host, char **path, char **request) {
  char *line1 = strtok(buffer, "\r\n");
  *request = strdup(line1);

  char *line2 = strtok(NULL, "\r\n");
  *host = strtok(line2, " ");
  *path = strtok(NULL, " ");
}

void forward_request(char *host, char *path, char *request, int client_sock) {
  int remote_sock;
  struct sockaddr_in remote_addr;
  char *ip_addr;
  struct hostent *host_info;

  host_info = gethostbyname(host);
  if (host_info == NULL) { sock_error("gethostbyname"); }

  ip_addr = inet_ntoa(*((struct in_addr *)host_info->h_addr_list[0]));

  remote_sock = socket(AF_INET, SOCK_STREAM, 0);
  if (remote_sock < 0) { sock_error("socket"); }

  memset(&remote_addr, 0, sizeof(remote_addr));
  remote_addr.sin_family = AF_INET;
  remote_addr.sin_addr.s_addr = inet_addr(ip_addr);
  remote_addr.sin_port = htons(80);

  if (connect(remote_sock, (struct sockaddr *)&remote_addr, sizeof(remote_addr)) < 0) { sock_error("connect"); }

  send(remote_sock, request, strlen(request), 0);

  close(remote_sock);
}

void sock_error(char *msg) {
  perror(msg);
  exit(1);
}