//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define DEFAULT_PORT_RANGE_START 1
#define DEFAULT_PORT_RANGE_END 65535
#define DEFAULT_TIMEOUT_SECS 1

typedef struct {
    char *hostname;
    int port_range_start;
    int port_range_end;
    int timeout_secs;
} port_scanner_options_t;

void print_usage(char *program_name) {
    printf("Usage: %s [options] <hostname>\n", program_name);
    printf("Options:\n");
    printf("  -p <port-range-start>:<port-range-end>  Specify the port range to scan (default: %d:%d)\n", DEFAULT_PORT_RANGE_START, DEFAULT_PORT_RANGE_END);
    printf("  -t <timeout-secs>                    Specify the timeout in seconds for each port scan (default: %d)\n", DEFAULT_TIMEOUT_SECS);
    printf("  -h                                   Print this help message and exit\n");
}

int parse_options(int argc, char **argv, port_scanner_options_t *options) {
    int opt;

    while ((opt = getopt(argc, argv, "p:t:h")) != -1) {
        switch (opt) {
            case 'p':
                if (sscanf(optarg, "%d:%d", &options->port_range_start, &options->port_range_end) != 2) {
                    fprintf(stderr, "Invalid port range specified: %s\n", optarg);
                    return -1;
                }
                break;
            case 't':
                options->timeout_secs = atoi(optarg);
                break;
            case 'h':
                print_usage(argv[0]);
                exit(0);
            default:
                fprintf(stderr, "Unknown option: %c\n", opt);
                return -1;
        }
    }

    if (optind >= argc) {
        fprintf(stderr, "Hostname not specified\n");
        return -1;
    }

    options->hostname = argv[optind];

    return 0;
}

int scan_port(char *hostname, int port) {
    struct sockaddr_in addr;
    int sockfd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(hostname);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        close(sockfd);
        return -1;
    }

    close(sockfd);
    return 0;
}

int main(int argc, char **argv) {
    port_scanner_options_t options;
    int i, port;

    memset(&options, 0, sizeof(options));

    options.port_range_start = DEFAULT_PORT_RANGE_START;
    options.port_range_end = DEFAULT_PORT_RANGE_END;
    options.timeout_secs = DEFAULT_TIMEOUT_SECS;

    if (parse_options(argc, argv, &options) == -1) {
        return 1;
    }

    printf("Scanning ports %d-%d on host %s with a timeout of %d seconds...\n",
        options.port_range_start, options.port_range_end, options.hostname, options.timeout_secs);

    for (i = options.port_range_start; i <= options.port_range_end; i++) {
        port = scan_port(options.hostname, i);
        if (port == 0) {
            printf("Port %d is open\n", i);
        }
    }

    return 0;
}