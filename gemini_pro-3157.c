//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 100
#define MAX_HOST_LEN 255

struct port_info {
    unsigned short port;
    char *service;
};

struct port_info ports[] = {
    { 21, "FTP" },
    { 22, "SSH" },
    { 23, "Telnet" },
    { 25, "SMTP" },
    { 80, "HTTP" },
    { 443, "HTTPS" },
    { 3306, "MySQL" },
    { 5432, "PostgreSQL" },
    { 27017, "MongoDB" },
    { 6379, "Redis" },
    { 9200, "Elasticsearch" },
    { 11211, "Memcached" },
    { 27017, "MongoDB" },
    { 6379, "Redis" },
    { 9200, "Elasticsearch" },
    { 11211, "Memcached" },
    { 0, NULL }
};

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        exit(1);
    }

    char *host = argv[1];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(host);

    for (int i = 0; ports[i].port != 0; i++) {
        addr.sin_port = htons(ports[i].port);

        int res = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));
        if (res == 0) {
            printf("%u - %s (open)\n", ports[i].port, ports[i].service);
        } else {
            printf("%u - %s (closed)\n", ports[i].port, ports[i].service);
        }
    }

    close(sockfd);
    return 0;
}