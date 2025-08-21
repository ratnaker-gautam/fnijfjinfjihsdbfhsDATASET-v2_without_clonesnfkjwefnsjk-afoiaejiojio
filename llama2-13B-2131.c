//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_PORTS 1024
#define MAX_HOSTNAME_LEN 256

struct host_info {
    int port;
    char hostname[MAX_HOSTNAME_LEN];
};

void init_host_info(struct host_info *hosts, int num_hosts) {
    int i;
    for (i = 0; i < num_hosts; i++) {
        hosts[i].port = 0;
        hosts[i].hostname[0] = '\0';
    }
}

void scan_ports(struct host_info *hosts, int num_hosts, int start_port, int end_port) {
    int i, port;
    for (i = start_port; i <= end_port; i++) {
        port = htons(i);
        if (connect(socket(AF_INET, SOCK_STREAM, 0), (struct sockaddr *)&port, sizeof(port)) == 1) {
            inet_ntop(AF_INET, &port, hosts[i / 8].hostname, sizeof(hosts[i / 8].hostname));
            hosts[i / 8].port = i;
        }
    }
}

int main(int argc, char **argv) {
    struct host_info hosts[MAX_PORTS];
    int num_hosts = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <host_list_file>\n", argv[0]);
        return 1;
    }

    init_host_info(hosts, MAX_PORTS);

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "Failed to open %s\n", argv[1]);
        return 2;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        char *host = line;
        char *port_str = strchr(host, ':');
        if (port_str) {
            *port_str = '\0';
            int port = atoi(port_str + 1);
            scan_ports(hosts, num_hosts, port, port);
            num_hosts++;
        }
    }

    fclose(file);

    for (int i = 0; i < num_hosts; i++) {
        printf("%d (%s)\n", hosts[i].port, hosts[i].hostname);
    }

    return 0;
}