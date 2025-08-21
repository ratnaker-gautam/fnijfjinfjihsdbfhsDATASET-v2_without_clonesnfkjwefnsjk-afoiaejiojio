//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_URLS 100
#define MAX_URL_LEN 1024
#define MAX_PING_TIME 10000

typedef struct url_node {
  char url[MAX_URL_LEN];
  int status;
  int ping_time;
  struct url_node *next;
} url_node_t;

url_node_t *head = NULL;
char *host_ip = NULL;

void add_url(char *url) {
  url_node_t *new_node = malloc(sizeof(url_node_t));
  strcpy(new_node->url, url);
  new_node->status = -1;
  new_node->ping_time = -1;
  new_node->next = NULL;

  if (head == NULL) {
    head = new_node;
  } else {
    url_node_t *current_node = head;
    while (current_node->next != NULL) {
      current_node = current_node->next;
    }
    current_node->next = new_node;
  }
}

int get_host_ip(char *host) {
  struct hostent *he;
  struct in_addr **addr_list;

  if ((he = gethostbyname(host)) == NULL) {
    return -1;
  }

  addr_list = (struct in_addr **)he->h_addr_list;

  host_ip = inet_ntoa(*addr_list[0]);

  return 0;
}

int ping_url(url_node_t *url_node) {
  int sockfd, n;
  struct timeval start, end;
  struct sockaddr_in serv_addr;
  char buffer[1024];

  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
    return -1;
  }

  serv_addr.sin_family = AF_INET;
  serv_addr.sin_port = htons(80);
  serv_addr.sin_addr.s_addr = inet_addr(host_ip);

  if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
    return -1;
  }

  sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", url_node->url);

  if ((n = write(sockfd, buffer, strlen(buffer))) < 0) {
    return -1;
  }

  gettimeofday(&start, NULL);

  if ((n = read(sockfd, buffer, sizeof(buffer))) < 0) {
    return -1;
  }

  gettimeofday(&end, NULL);

  url_node->status = (n > 0) ? 200 : -1;
  url_node->ping_time = (end.tv_sec - start.tv_sec) * 1000 + (end.tv_usec - start.tv_usec) / 1000;

  close(sockfd);

  return 0;
}

void print_urls() {
  url_node_t *current_node = head;

  printf("URL\t\tStatus\t\tPing Time\n");
  printf("---------------------------------------------------\n");

  while (current_node != NULL) {
    printf("%s\t\t%d\t\t%d ms\n", current_node->url, current_node->status, current_node->ping_time);
    current_node = current_node->next;
  }
}

int main(int argc, char *argv[]) {
  int opt, timeout = MAX_PING_TIME;
  char *url_file = NULL;

  while ((opt = getopt(argc, argv, "f:t:")) != -1) {
    switch (opt) {
      case 'f':
        url_file = optarg;
        break;
      case 't':
        timeout = atoi(optarg);
        break;
      default:
        printf("Usage: %s [-f url_file] [-t timeout]\n", argv[0]);
        return 1;
    }
  }

  if (url_file == NULL || access(url_file, R_OK) != 0) {
    printf("Error: URL file not found or inaccessible.\n");
    return 1;
  }

  FILE *fp = fopen(url_file, "r");

  char url[MAX_URL_LEN];

  while (fgets(url, sizeof(url), fp) != NULL) {
    url[strcspn(url, "\r\n")] = '\0';
    add_url(url);
  }

  fclose(fp);

  if (get_host_ip(head->url) != 0) {
    printf("Error: Could not resolve hostname.\n");
    return 1;
  }

  while (1) {
    url_node_t *current_node = head;

    while (current_node != NULL) {
      if (ping_url(current_node) != 0) {
        printf("Error: Could not ping URL %s.\n", current_node->url);
        current_node->status = -1;
        current_node->ping_time = -1;
      }
      current_node = current_node->next;
    }

    print_urls();

    sleep(timeout);
  }

  return 0;
}