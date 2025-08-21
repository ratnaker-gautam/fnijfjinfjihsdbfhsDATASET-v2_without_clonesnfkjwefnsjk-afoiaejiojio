//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_RULES 100
#define MAX_RULE_SIZE 100

struct rule {
  char *pattern;
  int port;
  int action; // 0 = allow, 1 = deny
};

struct firewall {
  struct rule rules[MAX_RULES];
  int num_rules;
};

int parse_rule(char *line, struct rule *rule) {
  char *pattern, *port, *action;

  pattern = strtok(line, " ");
  if (pattern == NULL) {
    return -1;
  }

  port = strtok(NULL, " ");
  if (port == NULL) {
    return -1;
  }

  action = strtok(NULL, " ");
  if (action == NULL) {
    return -1;
  }

  rule->pattern = malloc(strlen(pattern) + 1);
  strcpy(rule->pattern, pattern);

  rule->port = atoi(port);

  if (strcmp(action, "allow") == 0) {
    rule->action = 0;
  } else if (strcmp(action, "deny") == 0) {
    rule->action = 1;
  } else {
    return -1;
  }

  return 0;
}

void load_rules(char *filename, struct firewall *firewall) {
  FILE *fp;
  char line[MAX_RULE_SIZE];

  fp = fopen(filename, "r");
  if (fp == NULL) {
    perror("fopen");
    exit(1);
  }

  while (fgets(line, MAX_RULE_SIZE, fp) != NULL) {
    if (line[0] == '#') {
      continue;
    }

    if (parse_rule(line, &firewall->rules[firewall->num_rules]) == -1) {
      fprintf(stderr, "Error parsing rule: %s", line);
      continue;
    }

    firewall->num_rules++;
  }

  fclose(fp);
}

int check_rule(char *packet, struct rule *rule) {
  if (strstr(packet, rule->pattern) != NULL) {
    return rule->action;
  }

  return -1;
}

void handle_packet(char *packet, struct firewall *firewall) {
  int i;
  int action;

  for (i = 0; i < firewall->num_rules; i++) {
    action = check_rule(packet, &firewall->rules[i]);
    if (action != -1) {
      if (action == 0) {
        printf("Allowed packet: %s", packet);
      } else if (action == 1) {
        printf("Denied packet: %s", packet);
      }
      break;
    }
  }
}

void main(int argc, char *argv[]) {
  int sockfd;
  struct sockaddr_in addr;
  char packet[1024];
  struct firewall firewall;

  if (argc < 2) {
    fprintf(stderr, "Usage: %s <rules file>\n", argv[0]);
    exit(1);
  }

  load_rules(argv[1], &firewall);

  sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
  if (sockfd == -1) {
    perror("socket");
    exit(1);
  }

  addr.sin_family = AF_INET;
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_port = 0;

  if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    perror("bind");
    exit(1);
  }

  while (1) {
    int n;

    n = recvfrom(sockfd, packet, sizeof(packet), 0, NULL, NULL);
    if (n == -1) {
      perror("recvfrom");
      exit(1);
    }

    handle_packet(packet, &firewall);
  }

  close(sockfd);
}