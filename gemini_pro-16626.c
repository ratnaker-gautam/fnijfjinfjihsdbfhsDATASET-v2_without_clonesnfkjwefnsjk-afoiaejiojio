//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_RULES 100
#define MAX_RULE_SIZE 100

struct rule {
    char *src_ip;
    char *dst_ip;
    char *src_port;
    char *dst_port;
    char *protocol;
    int allow;
};

struct rule rules[MAX_RULES];
int num_rules = 0;

int load_rules(char *filename) {
    FILE *fp;
    char line[MAX_RULE_SIZE];
    char *fields[6];
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    while (fgets(line, MAX_RULE_SIZE, fp) != NULL) {
        if (num_rules >= MAX_RULES) {
            fprintf(stderr, "Error: too many rules\n");
            return -1;
        }

        fields[0] = strtok(line, " ");
        fields[1] = strtok(NULL, " ");
        fields[2] = strtok(NULL, " ");
        fields[3] = strtok(NULL, " ");
        fields[4] = strtok(NULL, " ");
        fields[5] = strtok(NULL, " \n");

        if (fields[0] == NULL || fields[1] == NULL || fields[2] == NULL || fields[3] == NULL || fields[4] == NULL || fields[5] == NULL) {
            fprintf(stderr, "Error: invalid rule format\n");
            return -1;
        }

        rules[num_rules].src_ip = strdup(fields[0]);
        rules[num_rules].dst_ip = strdup(fields[1]);
        rules[num_rules].src_port = strdup(fields[2]);
        rules[num_rules].dst_port = strdup(fields[3]);
        rules[num_rules].protocol = strdup(fields[4]);
        rules[num_rules].allow = atoi(fields[5]);

        num_rules++;
    }

    fclose(fp);

    return 0;
}

int check_rule(struct rule *rule, char *src_ip, char *dst_ip, char *src_port, char *dst_port, char *protocol) {
    if (strcmp(rule->src_ip, "*") == 0 || strcmp(rule->src_ip, src_ip) == 0) {
        if (strcmp(rule->dst_ip, "*") == 0 || strcmp(rule->dst_ip, dst_ip) == 0) {
            if (strcmp(rule->src_port, "*") == 0 || strcmp(rule->src_port, src_port) == 0) {
                if (strcmp(rule->dst_port, "*") == 0 || strcmp(rule->dst_port, dst_port) == 0) {
                    if (strcmp(rule->protocol, "*") == 0 || strcmp(rule->protocol, protocol) == 0) {
                        return rule->allow;
                    }
                }
            }
        }
    }

    return 0;
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno, addrlen, i;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <port> <rules file>\n", argv[0]);
        return 1;
    }

    portno = atoi(argv[1]);

    if (load_rules(argv[2]) < 0) {
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        return 1;
    }

    listen(sockfd, 5);

    addrlen = sizeof(cli_addr);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &addrlen);
        if (newsockfd < 0) {
            perror("accept");
            continue;
        }

        bzero(buffer, 1024);
        read(newsockfd, buffer, 1023);

        char *src_ip = inet_ntoa(cli_addr.sin_addr);
        char *src_port = "0";
        char *dst_ip = "0";
        char *dst_port = "0";
        char *protocol = "tcp";

        for (i = 0; i < num_rules; i++) {
            if (check_rule(&rules[i], src_ip, dst_ip, src_port, dst_port, protocol)) {
                write(newsockfd, "DENIED\n", 7);
                close(newsockfd);
                break;
            }
        }

        if (i == num_rules) {
            write(newsockfd, "ALLOWED\n", 8);
        }

        close(newsockfd);
    }

    close(sockfd);

    return 0;
}