//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <signal.h>
#include <getopt.h>
#include <stdbool.h>
#include <netdb.h>
#include <unistd.h>

#define DEFAULT_PORT_RANGE "1-1024"
#define DEFAULT_TIMEOUT_SEC 1
#define DEFAULT_RETRIES 3

static volatile sig_atomic_t sigint_received = false;

static void handle_sigint(int sig) {
    sigint_received = true;
}

static void print_error(const char *message) {
    fprintf(stderr, "%s: %s\n", message, strerror(errno));
}

static int create_socket(void) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        print_error("socket");
        return -1;
    }
    return sockfd;
}

static int connect_to_port(int sockfd, struct sockaddr_in *addr, int timeout_sec) {
    addr->sin_family = AF_INET;
    struct timeval tv;
    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        print_error("setsockopt");
        return -1;
    }
    if (setsockopt(sockfd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv)) < 0) {
        print_error("setsockopt");
        return -1;
    }
    if (connect(sockfd, (struct sockaddr *)addr, sizeof(*addr)) == -1) {
        if (errno != ETIMEDOUT) {
            print_error("connect");
        }
        return -1;
    }
    return 0;
}

static void scan_port(const char *host, int port, int timeout_sec, int retries) {
    int sockfd = create_socket();
    if (sockfd == -1) {
        return;
    }
    struct hostent *he = gethostbyname(host);
    if (he == NULL) {
        print_error("gethostbyname");
        close(sockfd);
        return;
    }
    struct sockaddr_in addr;
    memcpy(&addr.sin_addr, he->h_addr, he->h_length);
    addr.sin_port = htons(port);
    int result = -1;
    for (int i = 0; i < retries && result == -1 && !sigint_received; i++) {
        result = connect_to_port(sockfd, &addr, timeout_sec);
    }
    close(sockfd);
    if (result == 0) {
        printf("%s:%d open\n", host, port);
    } else if (result == -1 && !sigint_received) {
        printf("%s:%d closed\n", host, port);
    }
}

static void print_usage(const char *progname) {
    printf("Usage: %s [options] <host> <port-range>\n", progname);
    printf("Options:\n");
    printf("  -t <timeout>    Timeout in seconds (default: %d)\n", DEFAULT_TIMEOUT_SEC);
    printf("  -r <retries>    Number of retries (default: %d)\n", DEFAULT_RETRIES);
    printf("  -h              Print this help message\n");
    printf("Port-range format: <start>-<end>, e.g., 1-1024\n");
}

int main(int argc, char **argv) {
    int timeout_sec = DEFAULT_TIMEOUT_SEC;
    int retries = DEFAULT_RETRIES;
    bool show_help = false;
    int opt;
    while ((opt = getopt(argc, argv, "t:r:h")) != -1) {
        switch (opt) {
        case 't':
            timeout_sec = atoi(optarg);
            break;
        case 'r':
            retries = atoi(optarg);
            break;
        case 'h':
            show_help = true;
            break;
        default:
            fprintf(stderr, "Invalid option: %c\n", opt);
            show_help = true;
            break;
        }
    }
    if (argc - optind != 2 || show_help) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }
    const char *host = argv[optind];
    const char *port_range = argv[optind + 1];
    char *dash_pos = strchr(port_range, '-');
    if (dash_pos == NULL) {
        fprintf(stderr, "Invalid port-range: %s\n", port_range);
        return EXIT_FAILURE;
    }
    int start_port = atoi(port_range);
    int end_port = atoi(dash_pos + 1);
    if (start_port < 0 || start_port > 65535 || end_port < 0 || end_port > 65535 || start_port > end_port) {
        fprintf(stderr, "Invalid port-range: %s\n", port_range);
        return EXIT_FAILURE;
    }
    signal(SIGINT, handle_sigint);
    for (int port = start_port; port <= end_port && !sigint_received; port++) {
        scan_port(host, port, timeout_sec, retries);
    }
    return EXIT_SUCCESS;
}