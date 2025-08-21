//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_RULES 100
#define MAX_RULE_LEN 100

typedef struct rule {
  char src_ip[16];
  char dest_ip[16];
  int src_port;
  int dest_port;
  int protocol;
  int action;
} rule_t;

typedef struct firewall {
  rule_t rules[MAX_RULES];
  int num_rules;
} firewall_t;

firewall_t firewall;

void init_firewall() {
  firewall.num_rules = 0;
}

int add_rule(char *src_ip, char *dest_ip, int src_port, int dest_port, int protocol, int action) {
  if (firewall.num_rules >= MAX_RULES) {
    return -1;
  }

  strcpy(firewall.rules[firewall.num_rules].src_ip, src_ip);
  strcpy(firewall.rules[firewall.num_rules].dest_ip, dest_ip);
  firewall.rules[firewall.num_rules].src_port = src_port;
  firewall.rules[firewall.num_rules].dest_port = dest_port;
  firewall.rules[firewall.num_rules].protocol = protocol;
  firewall.rules[firewall.num_rules].action = action;

  firewall.num_rules++;

  return 0;
}

int check_rule(char *src_ip, char *dest_ip, int src_port, int dest_port, int protocol) {
  for (int i = 0; i < firewall.num_rules; i++) {
    if (strcmp(firewall.rules[i].src_ip, src_ip) == 0 &&
        strcmp(firewall.rules[i].dest_ip, dest_ip) == 0 &&
        firewall.rules[i].src_port == src_port &&
        firewall.rules[i].dest_port == dest_port &&
        firewall.rules[i].protocol == protocol) {
      return firewall.rules[i].action;
    }
  }

  return -1;
}

int main() {
  init_firewall();

  add_rule("192.168.1.1", "192.168.1.2", 80, 80, IPPROTO_TCP, 1);
  add_rule("192.168.1.2", "192.168.1.1", 80, 80, IPPROTO_TCP, 1);
  add_rule("192.168.1.1", "192.168.1.3", 22, 22, IPPROTO_TCP, 1);
  add_rule("192.168.1.3", "192.168.1.1", 22, 22, IPPROTO_TCP, 1);

  int action = check_rule("192.168.1.1", "192.168.1.2", 80, 80, IPPROTO_TCP);
  if (action == 1) {
    printf("Allow connection\n");
  } else {
    printf("Deny connection\n");
  }

  return 0;
}