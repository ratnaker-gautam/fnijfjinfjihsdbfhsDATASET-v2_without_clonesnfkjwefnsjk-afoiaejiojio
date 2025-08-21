//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_RULES 100

typedef struct rule {
    char *src_addr;
    char *src_port;
    char *dst_addr;
    char *dst_port;
    char *protocol;
    char *action;
} rule;

rule rules[MAX_RULES];

int num_rules = 0;

void load_rules(char *filename) {
    FILE *fp;
    char line[1024];
    char *fields[6];
    int i;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] == '#') {
            continue;
        }

        i = 0;
        fields[i++] = strtok(line, " ");
        while (fields[i++] = strtok(NULL, " "));

        if (i != 7) {
            fprintf(stderr, "Invalid rule: %s", line);
            continue;
        }

        rules[num_rules].src_addr = strdup(fields[0]);
        rules[num_rules].src_port = strdup(fields[1]);
        rules[num_rules].dst_addr = strdup(fields[2]);
        rules[num_rules].dst_port = strdup(fields[3]);
        rules[num_rules].protocol = strdup(fields[4]);
        rules[num_rules].action = strdup(fields[5]);

        num_rules++;
    }

    fclose(fp);
}

int match_rule(rule *rule, char *src_addr, char *src_port, char *dst_addr, char *dst_port, char *protocol) {
    if (strcmp(rule->src_addr, src_addr) != 0) {
        return 0;
    }

    if (strcmp(rule->src_port, src_port) != 0) {
        return 0;
    }

    if (strcmp(rule->dst_addr, dst_addr) != 0) {
        return 0;
    }

    if (strcmp(rule->dst_port, dst_port) != 0) {
        return 0;
    }

    if (strcmp(rule->protocol, protocol) != 0) {
        return 0;
    }

    return 1;
}

int main(int argc, char **argv) {
    char *filename;
    char *src_addr;
    char *src_port;
    char *dst_addr;
    char *dst_port;
    char *protocol;
    int i;

    if (argc != 8) {
        fprintf(stderr, "Usage: %s <filename> <src_addr> <src_port> <dst_addr> <dst_port> <protocol> <action>\n", argv[0]);
        exit(1);
    }

    filename = argv[1];
    src_addr = argv[2];
    src_port = argv[3];
    dst_addr = argv[4];
    dst_port = argv[5];
    protocol = argv[6];

    load_rules(filename);

    for (i = 0; i < num_rules; i++) {
        if (match_rule(&rules[i], src_addr, src_port, dst_addr, dst_port, protocol)) {
            printf("%s\n", rules[i].action);
            exit(0);
        }
    }

    printf("Default\n");
    return 0;
}