//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_RULES 10

struct rule {
    char *source_ip;
    char *destination_ip;
    char *source_port;
    char *destination_port;
    char *protocol;
    char *action;
};

struct firewall {
    struct rule rules[MAX_RULES];
    int num_rules;
};

int load_rules(struct firewall *firewall, char *filename) {
    FILE *fp;
    char line[1024];
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *fields[6];
        char *field;
        int j;

        field = strtok(line, " ");
        for (j = 0; j < 6; j++) {
            fields[j] = field;
            field = strtok(NULL, " ");
        }

        firewall->rules[i].source_ip = strdup(fields[0]);
        firewall->rules[i].destination_ip = strdup(fields[1]);
        firewall->rules[i].source_port = strdup(fields[2]);
        firewall->rules[i].destination_port = strdup(fields[3]);
        firewall->rules[i].protocol = strdup(fields[4]);
        firewall->rules[i].action = strdup(fields[5]);
        i++;
    }

    firewall->num_rules = i;

    fclose(fp);

    return 0;
}

int check_rule(struct firewall *firewall, struct sockaddr_in *addr, char *port, char *protocol) {
    int i;

    for (i = 0; i < firewall->num_rules; i++) {
        if (strcmp(firewall->rules[i].source_ip, "*") == 0 || strcmp(firewall->rules[i].source_ip, addr->sin_addr.s_addr) == 0) {
            if (strcmp(firewall->rules[i].destination_ip, "*") == 0 || strcmp(firewall->rules[i].destination_ip, addr->sin_addr.s_addr) == 0) {
                if (strcmp(firewall->rules[i].source_port, "*") == 0 || strcmp(firewall->rules[i].source_port, port) == 0) {
                    if (strcmp(firewall->rules[i].destination_port, "*") == 0 || strcmp(firewall->rules[i].destination_port, port) == 0) {
                        if (strcmp(firewall->rules[i].protocol, "*") == 0 || strcmp(firewall->rules[i].protocol, protocol) == 0) {
                            return strcmp(firewall->rules[i].action, "ALLOW");
                        }
                    }
                }
            }
        }
    }

    return -1;
}

int main(int argc, char *argv[]) {
    struct firewall firewall;
    struct sockaddr_in addr;
    char *port;
    char *protocol;
    int sockfd;
    int n;
    char buffer[1024];

    if (argc != 5) {
        fprintf(stderr, "Usage: %s <interface> <port> <protocol> <rules file>\n", argv[0]);
        return -1;
    }

    if (load_rules(&firewall, argv[4]) != 0) {
        fprintf(stderr, "Error loading rules file\n");
        return -1;
    }

    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(argv[1]);
    addr.sin_port = htons(atoi(argv[2]));

    port = argv[2];
    protocol = argv[3];

    while (1) {
        n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &addr, sizeof(addr));
        if (n == -1) {
            perror("recvfrom");
            return -1;
        }

        if (check_rule(&firewall, &addr, port, protocol) == 1) {
            printf("Packet allowed\n");
        } else {
            printf("Packet blocked\n");
        }
    }

    close(sockfd);

    return 0;
}