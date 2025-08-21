//GEMINI-pro DATASET v1.0 Category: Website Uptime Monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <signal.h>
#include <time.h>
#include <pthread.h>

#define DEFAULT_PORT 80
#define DEFAULT_TIMEOUT 5
#define DEFAULT_INTERVAL 600
#define MAX_URL_LENGTH 256

typedef struct {
    char *url;
    int port;
    int timeout;
    int interval;
    int status;
    time_t last_checked;
} website;

static volatile int running = 1;

static void usage(char *argv[]) {
    printf("Usage: %s <url> [options]\n", argv[0]);
    printf("Options:\n");
    printf("  -p <port>    Set the port to monitor (default: %d)\n", DEFAULT_PORT);
    printf("  -t <timeout> Set the timeout in seconds (default: %d)\n", DEFAULT_TIMEOUT);
    printf("  -i <interval> Set the interval between checks in seconds (default: %d)\n", DEFAULT_INTERVAL);
    printf("  -h           Display this help message\n");
    exit(EXIT_FAILURE);
}

static void parse_args(int argc, char *argv[], website *w) {
    int c;
    while ((c = getopt(argc, argv, "p:t:i:h")) != -1) {
        switch (c) {
            case 'p':
                w->port = atoi(optarg);
                break;
            case 't':
                w->timeout = atoi(optarg);
                break;
            case 'i':
                w->interval = atoi(optarg);
                break;
            case 'h':
                usage(argv);
                break;
            default:
                usage(argv);
                break;
        }
    }
    if (argc - optind != 1) {
        usage(argv);
    }
    w->url = argv[optind];
}

static int create_socket(website *w) {
    struct sockaddr_in addr;
    struct hostent *host;
    int sockfd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return -1;
    }

    host = gethostbyname(w->url);
    if (host == NULL) {
        herror("gethostbyname");
        return -1;
    }

    addr.sin_family = AF_INET;
    addr.sin_port = htons(w->port);
    memcpy(&addr.sin_addr, host->h_addr, host->h_length);

    if (connect(sockfd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return -1;
    }

    return sockfd;
}

static int check_website(website *w) {
    int sockfd;
    char buf[4096];
    int n;
    time_t now;

    sockfd = create_socket(w);
    if (sockfd < 0) {
        return -1;
    }

    n = read(sockfd, buf, sizeof(buf));
    if (n < 0) {
        perror("read");
        close(sockfd);
        return -1;
    }

    close(sockfd);

    now = time(NULL);
    w->status = (n > 0) ? 1 : 0;
    w->last_checked = now;

    return 0;
}

static void *monitor_thread(void *arg) {
    website *w = (website *)arg;

    while (running) {
        if (check_website(w) < 0) {
            printf("Error checking website: %s\n", w->url);
            break;
        }

        sleep(w->interval);
    }

    return NULL;
}

static void signal_handler(int sig) {
    running = 0;
}

int main(int argc, char *argv[]) {
    website w;
    pthread_t tid;
    struct sigaction sa;

    memset(&w, 0, sizeof(w));
    w.url = NULL;
    w.port = DEFAULT_PORT;
    w.timeout = DEFAULT_TIMEOUT;
    w.interval = DEFAULT_INTERVAL;
    w.status = -1;
    w.last_checked = 0;

    parse_args(argc, argv, &w);

    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sa.sa_handler = signal_handler;
    if (sigaction(SIGINT, &sa, NULL) < 0) {
        perror("sigaction");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&tid, NULL, monitor_thread, &w) != 0) {
        perror("pthread_create");
        exit(EXIT_FAILURE);
    }

    pthread_join(tid, NULL);

    printf("Website uptime monitor stopped.\n");

    return EXIT_SUCCESS;
}