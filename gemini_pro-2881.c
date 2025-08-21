//GEMINI-pro DATASET v1.0 Category: Internet Speed Test Application ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define BUFFERSIZE (1024 * 1024)

struct timeval start, stop;

double elapsed() {
    return 1000000 * (stop.tv_sec - start.tv_sec) + stop.tv_usec - start.tv_usec;
}

void download_test(char *url) {
    printf("Downloading %s\n", url);
    FILE *fp = fopen(url, "rb");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    char *buffer = malloc(BUFFERSIZE);
    if (buffer == NULL) {
        perror("malloc");
        exit(1);
    }

    gettimeofday(&start, NULL);
    while (fread(buffer, 1, BUFFERSIZE, fp) == BUFFERSIZE)
        ;
    gettimeofday(&stop, NULL);

    fclose(fp);
    free(buffer);

    printf("Download took %.3f ms\n", elapsed());
}

void upload_test(char *url) {
    printf("Uploading to %s\n", url);
    FILE *fp = fopen(url, "wb");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    char *buffer = malloc(BUFFERSIZE);
    if (buffer == NULL) {
        perror("malloc");
        exit(1);
    }

    gettimeofday(&start, NULL);
    while (fwrite(buffer, 1, BUFFERSIZE, fp) == BUFFERSIZE)
        ;
    gettimeofday(&stop, NULL);

    fclose(fp);
    free(buffer);

    printf("Upload took %.3f ms\n", elapsed());
}

int main(int argc, char **argv) {
    if (argc < 3) {
        printf("Usage: %s <download URL> <upload URL>\n", argv[0]);
        exit(1);
    }

    download_test(argv[1]);
    upload_test(argv[2]);

    return 0;
}