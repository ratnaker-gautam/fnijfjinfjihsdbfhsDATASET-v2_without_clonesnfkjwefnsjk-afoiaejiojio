//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_DATE_LENGTH 50

// Mutex for critical section
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for thread synchronization
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Thread ID array
pthread_t threads[MAX_THREADS];

// Date format string
const char *date_format = "dd/mm/yyyy";

// Function to convert date string to time_t
time_t strtotime(const char *date_str) {
    struct tm tm;
    strptime(date_str, date_format, &tm);
    return mktime(&tm);
}

// Function to print the current date and time
void print_date(void *arg) {
    char date_str[MAX_DATE_LENGTH];
    time_t now = time(NULL);
    strftime(date_str, MAX_DATE_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));
    printf("Current date and time: %s\n", date_str);
}

// Function to convert date string to natural language format
void *convert_date(void *arg) {
    char date_str[MAX_DATE_LENGTH];
    strcpy(date_str, (char *)arg);
    time_t date_time = strtotime(date_str);
    struct tm *tm = localtime(&date_time);

    char day_str[10];
    char month_str[10];
    char year_str[10];

    strftime(day_str, 10, "%d", tm);
    strftime(month_str, 10, "%b", tm);
    strftime(year_str, 10, "%Y", tm);

    char *natural_date = (char *)malloc(100 * sizeof(char));
    sprintf(natural_date, "Today is %s, %s %d, %s.", day_str, month_str, tm->tm_mday, year_str);

    printf("Natural language date: %s\n", natural_date);
    free(natural_date);

    return NULL;
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create threads
    int num_threads = rand() % MAX_THREADS + 1;
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, convert_date, (void *)"2021-12-31");
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}