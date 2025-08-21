//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

#define MAX_RULES 100
#define MAX_RULE_SIZE 100

struct rule {
    char *ip_address;
    int port;
    char *action;
};

struct firewall {
    struct rule rules[MAX_RULES];
    int num_rules;
};

struct firewall *firewall_new() {
    struct firewall *fw = malloc(sizeof(struct firewall));
    if (!fw) {
        perror("malloc");
        return NULL;
    }
    fw->num_rules = 0;
    return fw;
}

void firewall_free(struct firewall *fw) {
    if (!fw) {
        return;
    }

    for (int i = 0; i < fw->num_rules; i++) {
        free(fw->rules[i].ip_address);
        free(fw->rules[i].action);
    }

    free(fw);
}

int firewall_add_rule(struct firewall *fw, char *ip_address, int port, char *action) {
    if (!fw) {
        return -1;
    }

    if (fw->num_rules >= MAX_RULES) {
        return -1;
    }

    struct rule *rule = &fw->rules[fw->num_rules++];

    rule->ip_address = strdup(ip_address);
    rule->port = port;
    rule->action = strdup(action);

    return 0;
}

int firewall_load_rules(struct firewall *fw, char *filename) {
    if (!fw) {
        return -1;
    }

    FILE *fp = fopen(filename, "r");
    if (!fp) {
        perror("fopen");
        return -1;
    }

    char line[MAX_RULE_SIZE];

    while (fgets(line, sizeof(line), fp)) {
        char *ip_address, *port, *action;

        ip_address = strtok(line, " ");
        port = strtok(NULL, " ");
        action = strtok(NULL, "\n");

        if (!ip_address || !port || !action) {
            continue;
        }

        int port_number = atoi(port);
        if (port_number <= 0) {
            continue;
        }

        firewall_add_rule(fw, ip_address, port_number, action);
    }

    fclose(fp);

    return 0;
}

int firewall_check_packet(struct firewall *fw, struct sockaddr_in *addr, int port) {
    if (!fw) {
        return -1;
    }

    for (int i = 0; i < fw->num_rules; i++) {
        struct rule *rule = &fw->rules[i];

        if (!strcmp(rule->ip_address, inet_ntoa(addr->sin_addr)) &&
            rule->port == port) {
            if (!strcmp(rule->action, "ALLOW")) {
                return 1;
            } else if (!strcmp(rule->action, "DENY")) {
                return -1;
            }
        }
    }

    return 0;
}

int main(int argc, char **argv) {
    struct firewall *fw = firewall_new();
    if (!fw) {
        return -1;
    }

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        firewall_free(fw);
        return -1;
    }

    if (firewall_load_rules(fw, argv[1]) == -1) {
        fprintf(stderr, "Error loading rules from file\n");
        firewall_free(fw);
        return -1;
    }

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        firewall_free(fw);
        return -1;
    }

    struct sockaddr_in addr;

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(514);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        firewall_free(fw);
        close(sockfd);
        return -1;
    }

    while (1) {
        char buf[1024];
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);

        int n = recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&client_addr, &client_addr_len);
        if (n == -1) {
            perror("recvfrom");
            break;
        }

        int port = ntohs(client_addr.sin_port);

        int result = firewall_check_packet(fw, &client_addr, port);

        if (result == 1) {
            printf("Packet from %s:%d allowed\n", inet_ntoa(client_addr.sin_addr), port);
        } else if (result == -1) {
            printf("Packet from %s:%d denied\n", inet_ntoa(client_addr.sin_addr), port);
        }
    }

    close(sockfd);
    firewall_free(fw);

    return 0;
}