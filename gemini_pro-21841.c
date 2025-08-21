//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

#define DEFAULT_TIMEOUT 3
#define DEFAULT_PORT_RANGE_START 0
#define DEFAULT_PORT_RANGE_END 65535

static int verbose = 0;
static int timeout = DEFAULT_TIMEOUT;
static int port_range_start = DEFAULT_PORT_RANGE_START;
static int port_range_end = DEFAULT_PORT_RANGE_END;

void usage(char *program_name) {
    printf("Usage: %s [options] <target>\n", program_name);
    printf("Options:\n");
    printf("  -v, --verbose         Enable verbose output\n");
    printf("  -t, --timeout <secs>   Set timeout in seconds (default: %d)\n", DEFAULT_TIMEOUT);
    printf("  -p, --port <range>     Set port range to scan (default: %d-%d)\n", DEFAULT_PORT_RANGE_START, DEFAULT_PORT_RANGE_END);
    printf("  -h, --help            Display this help message\n");
}

int scan_port(char *target, int port) {
    struct sockaddr_in addr;
    int sockfd;
    int ret;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return -1;
    }

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(target);

    ret = connect(sockfd, (struct sockaddr *) &addr, sizeof(addr));
    if (ret == -1) {
        if (verbose) {
            fprintf(stderr, "Port %d: closed\n", port);
        }
        close(sockfd);
        return 0;
    } else {
        if (verbose) {
            fprintf(stderr, "Port %d: open\n", port);
        }
        close(sockfd);
        return 1;
    }
}

int main(int argc, char *argv[]) {
    char *target;
    int i;
    int open_ports = 0;

    while ((i = getopt(argc, argv, "vht:p:")) != -1) {
        switch (i) {
            case 'v':
                verbose = 1;
                break;
            case 't':
                timeout = atoi(optarg);
                break;
            case 'p':
                if (sscanf(optarg, "%d-%d", &port_range_start, &port_range_end) != 2) {
                    usage(argv[0]);
                    exit(EXIT_FAILURE);
                }
                break;
            case 'h':
                usage(argv[0]);
                exit(EXIT_SUCCESS);
            default:
                usage(argv[0]);
                exit(EXIT_FAILURE);
        }
    }

    if (argc - optind != 1) {
        usage(argv[0]);
        exit(EXIT_FAILURE);
    }

    target = argv[optind];

    if (port_range_start > port_range_end) {
        fprintf(stderr, "Invalid port range: %d-%d\n", port_range_start, port_range_end);
        exit(EXIT_FAILURE);
    }

    if (verbose) {
        printf("Scanning target: %s\n", target);
        printf("Port range: %d-%d\n", port_range_start, port_range_end);
    }

    for (i = port_range_start; i <= port_range_end; i++) {
        if (scan_port(target, i)) {
            open_ports++;
        }
    }

    if (verbose) {
        printf("Scan complete: %d open ports found\n", open_ports);
    }

    return EXIT_SUCCESS;
}