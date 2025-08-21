//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define RESPONSE_SIZE 128

typedef struct {
    char input[BUFFER_SIZE];
    char response[RESPONSE_SIZE];
} DateConverterArgs;

void *convert_date(void *args) {
    DateConverterArgs *dateArgs = (DateConverterArgs *)args;

    struct tm tm;
    char buffer[BUFFER_SIZE];
    
    // Attempt to parse the input date
    if (strptime(dateArgs->input, "%Y-%m-%d", &tm) == NULL) {
        snprintf(dateArgs->response, RESPONSE_SIZE, "Invalid date format. Please use YYYY-MM-DD.");
    } else {
        // Convert it to the desired format
        strftime(buffer, sizeof(buffer), "The date you provided is: %B %d, %Y.", &tm);
        snprintf(dateArgs->response, RESPONSE_SIZE, "%s", buffer);
    }

    pthread_exit(NULL);
}

void get_input(DateConverterArgs *args) {
    printf("Enter a date (format: YYYY-MM-DD): ");
    fgets(args->input, BUFFER_SIZE, stdin);
    args->input[strcspn(args->input, "\n")] = 0; // Remove newline character
}

int main() {
    pthread_t thread;
    DateConverterArgs args;

    while (1) {
        get_input(&args);

        if (strcmp(args.input, "exit") == 0) {
            printf("Exiting the date converter.\n");
            break;
        }

        // Creating a thread for asynchronous date conversion
        if (pthread_create(&thread, NULL, convert_date, (void *)&args)) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }

        // Wait for conversion to complete
        pthread_join(thread, NULL);

        // Output the result
        printf("%s\n", args.response);
    }

    return 0;
}