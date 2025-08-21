//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: distributed
#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10

typedef struct client {
  int fd;
  struct sockaddr_in addr;
  int pid;
  int ppid;
  char *comm;
  struct client *next;
} client_t;

client_t *head = NULL;

void add_client(int fd, struct sockaddr_in addr, int pid, int ppid, char *comm) {
  client_t *new_client = malloc(sizeof(client_t));
  if (new_client == NULL) {
    perror("malloc");
    exit(1);
  }
  new_client->fd = fd;
  new_client->addr = addr;
  new_client->pid = pid;
  new_client->ppid = ppid;
  new_client->comm = strdup(comm);
  new_client->next = head;
  head = new_client;
}

void remove_client(int fd) {
  client_t *prev = NULL;
  client_t *curr = head;
  while (curr != NULL) {
    if (curr->fd == fd) {
      if (prev == NULL) {
        head = curr->next;
      } else {
        prev->next = curr->next;
      }
      free(curr->comm);
      free(curr);
      return;
    }
    prev = curr;
    curr = curr->next;
  }
}

void send_process_list(int fd) {
  char buf[1024];
  int n;
  FILE *fp = popen("ps -aux", "r");
  if (fp == NULL) {
    perror("popen");
    exit(1);
  }
  while ((n = fread(buf, 1, sizeof(buf), fp)) > 0) {
    send(fd, buf, n, 0);
  }
  pclose(fp);
}

void handle_client(int fd) {
  char buf[1024];
  int n;
  while ((n = recv(fd, buf, sizeof(buf), 0)) > 0) {
    if (buf[0] == 'l') {
      send_process_list(fd);
    } else if (buf[0] == 'q') {
      remove_client(fd);
      close(fd);
      return;
    }
  }
  if (n == 0) {
    remove_client(fd);
    close(fd);
  } else {
    perror("recv");
    exit(1);
  }
}

int main(int argc, char *argv[]) {
  int sockfd, newsockfd, pid;
  socklen_t clilen;
  struct sockaddr_in serv_addr, cli_addr;

  sockfd = socket(AF_INET, SOCK_STREAM, 0);
  if (sockfd < 0) {
    perror("socket");
    exit(1);
  }

  bzero((char *) &serv_addr, sizeof(serv_addr));
  serv_addr.sin_family = AF_INET;
  serv_addr.sin_addr.s_addr = INADDR_ANY;
  serv_addr.sin_port = htons(PORT);

  if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
    perror("bind");
    exit(1);
  }

  listen(sockfd, MAX_CLIENTS);

  while (1) {
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
      perror("accept");
      exit(1);
    }

    pid = fork();
    if (pid == 0) {
      close(sockfd);
      handle_client(newsockfd);
      exit(0);
    } else {
      close(newsockfd);
    }
  }

  return 0;
}