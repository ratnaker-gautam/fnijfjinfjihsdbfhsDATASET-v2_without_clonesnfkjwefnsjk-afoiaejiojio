//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <linux/if.h>
#include <linux/netfilter.h>
#include <net/if_arp.h>
#include <errno.h>

#define MAX_RULES 100
#define MAX_BLOCK_LIST 100

struct rule {
    char dst_ip[16];
    char src_ip[16];
    int dst_port;
    int src_port;
    char action;
};

struct block_list {
    char ip[16];
    int port;
};

struct rule rules[MAX_RULES];
struct block_list block_list[MAX_BLOCK_LIST];
int num_rules = 0;
int num_block_list = 0;

int init_firewall() {
    FILE *fp;
    char line[100];
    char *token;

    // Read the firewall rules from a file
    fp = fopen("firewall.rules", "r");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(line, sizeof(line), fp)) {
        // Parse the rule
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "allow") == 0) {
            rules[num_rules].action = 'a';
        } else if (strcmp(token, "block") == 0) {
            rules[num_rules].action = 'b';
        } else {
            continue;
        }

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(rules[num_rules].dst_ip, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        rules[num_rules].dst_port = atoi(token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(rules[num_rules].src_ip, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        rules[num_rules].src_port = atoi(token);

        num_rules++;
    }

    fclose(fp);

    // Read the block list from a file
    fp = fopen("block_list.txt", "r");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(line, sizeof(line), fp)) {
        // Parse the block list entry
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(block_list[num_block_list].ip, token);

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        block_list[num_block_list].port = atoi(token);

        num_block_list++;
    }

    fclose(fp);

    return 0;
}

int check_rule(struct rule *rule, struct sockaddr_in *src_addr, struct sockaddr_in *dst_addr) {
    if (rule->action == 'a') {
        return 1;
    } else if (rule->action == 'b') {
        return 0;
    } else {
        return -1;
    }
}

int check_block_list(struct block_list *block_list, struct sockaddr_in *src_addr, struct sockaddr_in *dst_addr) {
    int i;

    for (i = 0; i < num_block_list; i++) {
        if (strcmp(block_list[i].ip, inet_ntoa(src_addr->sin_addr)) == 0 && block_list[i].port == ntohs(src_addr->sin_port)) {
            return 1;
        }

        if (strcmp(block_list[i].ip, inet_ntoa(dst_addr->sin_addr)) == 0 && block_list[i].port == ntohs(dst_addr->sin_port)) {
            return 1;
        }
    }

    return 0;
}

int main() {
    int sockfd, nfds;
    struct sockaddr_in src_addr, dst_addr;
    socklen_t src_addr_len, dst_addr_len;
    int i;

    // Initialize the firewall
    if (init_firewall() < 0) {
        perror("init_firewall() failed");
        exit(EXIT_FAILURE);
    }

    // Create a raw socket
    sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_TCP);
    if (sockfd < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Set the socket options
    setsockopt(sockfd, IPPROTO_IP, IP_HDRINCL, &nfds, sizeof(nfds));

    // Bind the socket to the loopback interface
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_LOOPBACK;
    addr.sin_port = htons(0);
    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Main loop
    while (1) {
        // Receive a packet
        src_addr_len = sizeof(src_addr);
        dst_addr_len = sizeof(dst_addr);
        if (recvfrom(sockfd, NULL, 0, MSG_PEEK, (struct sockaddr *)&src_addr, &src_addr_len) < 0) {
            perror("recvfrom() failed");
            exit(EXIT_FAILURE);
        }

        if (recvfrom(sockfd, NULL, 0, MSG_PEEK, (struct sockaddr *)&dst_addr, &dst_addr_len) < 0) {
            perror("recvfrom() failed");
            exit(EXIT_FAILURE);
        }

        // Check if the packet is allowed
        for (i = 0; i < num_rules; i++) {
            if (check_rule(&rules[i], &src_addr, &dst_addr) == 1) {
                // The packet is allowed
                break;
            }
        }

        if (i == num_rules) {
            // The packet is not allowed
            if (check_block_list(block_list, &src_addr, &dst_addr) == 1) {
                // The packet is in the block list
                printf("Packet blocked from %s:%d to %s:%d\n", inet_ntoa(src_addr.sin_addr), ntohs(src_addr.sin_port), inet_ntoa(dst_addr.sin_addr), ntohs(dst_addr.sin_port));
                continue;
            } else {
                // The packet is not in the block list
                printf("Packet dropped from %s:%d to %s:%d\n", inet_ntoa(src_addr.sin_addr), ntohs(src_addr.sin_port), inet_ntoa(dst_addr.sin_addr), ntohs(dst_addr.sin_port));
                continue;
            }
        }

        // The packet is allowed
        printf("Packet allowed from %s:%d to %s:%d\n", inet_ntoa(src_addr.sin_addr), ntohs(src_addr.sin_port), inet_ntoa(dst_addr.sin_addr), ntohs(dst_addr.sin_port));

        // Receive the packet
        if (recvfrom(sockfd, NULL, 0, 0, (struct sockaddr *)&src_addr, &src_addr_len) < 0) {
            perror("recvfrom() failed");
            exit(EXIT_FAILURE);
        }

        if (recvfrom(sockfd, NULL, 0, 0, (struct sockaddr *)&dst_addr, &dst_addr_len) < 0) {
            perror("recvfrom() failed");
            exit(EXIT_FAILURE);
        }
    }

    // Close the socket
    close(sockfd);

    return 0;
}