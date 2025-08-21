//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <locale.h>
#include <wchar.h>
#include <wctype.h>

#define NUM_THREADS 3

struct thread_data {
    int thread_id;
    char *date_str;
};

void *convert_date(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int thread_id = data->thread_id;
    char *date_str = data->date_str;

    setlocale(LC_TIME, "");
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);

    wchar_t wdate_str[80];
    wcsftime(wdate_str, 80, L"%A, %B %d, %Y", tm_info);

    char date_buffer[80];
    wcstombs(date_buffer, wdate_str, 80);

    printf("Thread %d: Converted date: %s\n", thread_id, date_buffer);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].date_str = "January 1, 2022";
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, convert_date, &thread_data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}