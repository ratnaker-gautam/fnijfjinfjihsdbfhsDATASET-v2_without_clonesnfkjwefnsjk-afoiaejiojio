//Falcon-180B DATASET v1.0 Category: URL Sanitizer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_URL_LENGTH 2048

struct url_data {
    char url[MAX_URL_LENGTH];
    int valid;
};

void *sanitize_url(void *arg) {
    struct url_data *data = (struct url_data *) arg;
    char *url = data->url;
    int len = strlen(url);
    int i = 0;

    for (i = 0; i < len; i++) {
        if (!isalnum(url[i]) && url[i]!= '.' && url[i]!= '-' && url[i]!= '_') {
            url[i] = '_';
        }
    }

    data->valid = 1;
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct url_data data[MAX_THREADS];
    int i, rc;

    for (i = 0; i < MAX_THREADS; i++) {
        sprintf(data[i].url, "thread_%d.html", i);
        pthread_create(&threads[i], NULL, sanitize_url, &data[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        printf("URL %d: %s\n", i, data[i].url);
    }

    return 0;
}