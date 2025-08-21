//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define SEC_TO_MICROSEC 1000000
#define MAX_RETRIES 5

typedef struct {
    char *url;
    size_t size;
    unsigned int num_retries;
} test_config_t;

static int download_file(const char *url, char **buf, size_t *size) {
    FILE *fp = fopen(url, "rb");
    if (fp == NULL) {
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    *size = ftell(fp);
    rewind(fp);

    *buf = malloc(*size);
    if (*buf == NULL) {
        fclose(fp);
        return -1;
    }

    if (fread(*buf, 1, *size, fp) != *size) {
        free(*buf);
        fclose(fp);
        return -1;
    }

    fclose(fp);
    return 0;
}

static int64_t get_time_us() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * SEC_TO_MICROSEC + ts.tv_nsec / 1000;
}

static double calculate_speed(size_t size, int64_t time_us) {
    return (double)size * 8 / time_us;
}

static int run_test(test_config_t *config) {
    char *buf = NULL;
    size_t size = 0;
    int64_t start_time, end_time;
    double speed;

    for (int i = 0; i < config->num_retries; i++) {
        if (download_file(config->url, &buf, &size) != 0) {
            fprintf(stderr, "Error downloading file: %s\n", config->url);
            continue;
        }

        free(buf);

        start_time = get_time_us();
        if (download_file(config->url, &buf, &size) != 0) {
            fprintf(stderr, "Error downloading file: %s\n", config->url);
            continue;
        }
        end_time = get_time_us();

        speed = calculate_speed(size, end_time - start_time);
        if (speed != 0) {
            return speed;
        }
    }

    return -1;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <URL>\n", argv[0]);
        return EXIT_FAILURE;
    }

    test_config_t config = {
        .url = argv[1],
        .size = 0,
        .num_retries = MAX_RETRIES,
    };

    double speed = run_test(&config);
    if (speed < 0) {
        fprintf(stderr, "Failed to measure speed\n");
        return EXIT_FAILURE;
    }

    printf("Speed: %.2f Mbps\n", speed);
    return EXIT_SUCCESS;
}