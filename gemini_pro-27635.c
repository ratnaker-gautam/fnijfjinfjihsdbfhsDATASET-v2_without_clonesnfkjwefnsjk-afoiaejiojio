//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: mind-bending
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <arpa/inet.h>

#define NETSHELL_PORT 4444

typedef struct netshell_hdr {
    uint32_t magic;
    uint16_t cmd;
    uint16_t len;
} __attribute__((packed)) netshell_hdr_t;

typedef enum netshell_cmd {
    NETSHELL_CMD_PING = 0,
    NETSHELL_CMD_REBOOT = 1,
    NETSHELL_CMD_SHELL = 2,
    NETSHELL_CMD_FILE = 3,
    NETSHELL_CMD_PORT = 4,
    NETSHELL_CMD_LAST
} __attribute__((packed)) netshell_cmd_t;

typedef struct netshell_ping {
    uint32_t timestamp;
} __attribute__((packed)) netshell_ping_t;

typedef struct netshell_reboot {
    uint8_t reason;
} __attribute__((packed)) netshell_reboot_t;

typedef struct netshell_shell {
    uint8_t shell;
} __attribute__((packed)) netshell_shell_t;

typedef struct netshell_file {
    uint8_t file;
    uint32_t offset;
    uint32_t len;
} __attribute__((packed)) netshell_file_t;

typedef struct netshell_port {
    uint16_t port;
} __attribute__((packed)) netshell_port_t;

netshell_hdr_t netshell_hdr = {
    .magic = 0xDEADBEEF,
};

netshell_ping_t netshell_ping = {};

netshell_reboot_t netshell_reboot = {};

netshell_shell_t netshell_shell = {};

netshell_file_t netshell_file = {};

netshell_port_t netshell_port = {};

int main(int argc, char **argv) {
    int sockfd;
    struct sockaddr_in servaddr;

    if (argc != 2) {
        printf("Usage: %s <ip>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return 1;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(NETSHELL_PORT);
    inet_pton(AF_INET, argv[1], &servaddr.sin_addr);

    for (;;) {
        printf("> ");
        fflush(stdout);

        char buf[4096];
        int len = read(0, buf, sizeof(buf));
        if (len == -1) {
            perror("read");
            return 1;
        }

        netshell_hdr.len = len;
        memcpy(buf, &netshell_hdr, sizeof(netshell_hdr));

        if (strcmp(buf, "ping") == 0) {
            netshell_hdr.cmd = NETSHELL_CMD_PING;
            sendto(sockfd, buf, len, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        } else if (strcmp(buf, "reboot") == 0) {
            netshell_hdr.cmd = NETSHELL_CMD_REBOOT;
            sendto(sockfd, buf, len, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        } else if (strcmp(buf, "shell") == 0) {
            netshell_hdr.cmd = NETSHELL_CMD_SHELL;
            sendto(sockfd, buf, len, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        } else if (strcmp(buf, "file") == 0) {
            netshell_hdr.cmd = NETSHELL_CMD_FILE;
            sendto(sockfd, buf, len, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        } else if (strcmp(buf, "port") == 0) {
            netshell_hdr.cmd = NETSHELL_CMD_PORT;
            sendto(sockfd, buf, len, 0, (struct sockaddr *)&servaddr, sizeof(servaddr));
        } else {
            printf("Unknown command\n");
        }

        struct sockaddr_in cliaddr;
        socklen_t cliaddr_len = sizeof(cliaddr);
        recvfrom(sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&cliaddr, &cliaddr_len);
    }

    return 0;
}