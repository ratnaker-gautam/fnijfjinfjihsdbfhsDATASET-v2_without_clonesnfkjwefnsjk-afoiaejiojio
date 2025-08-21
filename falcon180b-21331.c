//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IP_SIZE 16
#define MAX_SUBNET_SIZE 16

typedef struct {
    char ip[MAX_IP_SIZE];
    char subnet[MAX_SUBNET_SIZE];
    char gateway[MAX_IP_SIZE];
    char dns1[MAX_IP_SIZE];
    char dns2[MAX_IP_SIZE];
} config_t;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <config_file>\n", argv[0]);
        return 1;
    }

    FILE *fp;
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening config file.\n");
        return 1;
    }

    config_t config;
    memset(&config, 0, sizeof(config_t));

    char line[MAX_IP_SIZE];
    while (fgets(line, MAX_IP_SIZE, fp)!= NULL) {
        if (line[0] == '#' || line[0] == '\n') {
            continue;
        }

        char *token = strtok(line, " \t\r\n");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "ip") == 0) {
            strncpy(config.ip, strtok(NULL, " \t\r\n"), MAX_IP_SIZE);
        } else if (strcmp(token, "subnet") == 0) {
            strncpy(config.subnet, strtok(NULL, " \t\r\n"), MAX_SUBNET_SIZE);
        } else if (strcmp(token, "gateway") == 0) {
            strncpy(config.gateway, strtok(NULL, " \t\r\n"), MAX_IP_SIZE);
        } else if (strcmp(token, "dns1") == 0) {
            strncpy(config.dns1, strtok(NULL, " \t\r\n"), MAX_IP_SIZE);
        } else if (strcmp(token, "dns2") == 0) {
            strncpy(config.dns2, strtok(NULL, " \t\r\n"), MAX_IP_SIZE);
        }
    }

    fclose(fp);

    printf("IP address: %s\n", config.ip);
    printf("Subnet mask: %s\n", config.subnet);
    printf("Gateway: %s\n", config.gateway);
    printf("DNS server 1: %s\n", config.dns1);
    printf("DNS server 2: %s\n", config.dns2);

    return 0;
}