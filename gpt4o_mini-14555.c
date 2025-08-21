//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 256

// Struct to hold the input request
typedef struct {
    char natural_date[BUFFER_SIZE];
    char converted_date[BUFFER_SIZE];
} DateRequest;

// Function to convert natural language date to a standard date
void* convert_date(void* arg) {
    DateRequest* request = (DateRequest*)arg;
    struct tm tm = {0}; // Initialize struct to zeros
    char* input = request->natural_date;

    // Simplified parsing logic (for demonstration)
    if (strstr(input, "today")) {
        time_t now = time(NULL);
        struct tm *tm_now = localtime(&now);
        strftime(request->converted_date, BUFFER_SIZE, "%Y-%m-%d", tm_now);
    } else if (strstr(input, "tomorrow")) {
        time_t now = time(NULL);
        struct tm *tm_now = localtime(&now);
        tm_now->tm_mday += 1;
        mktime(tm_now); // Normalize the date
        strftime(request->converted_date, BUFFER_SIZE, "%Y-%m-%d", tm_now);
    } else if (strstr(input, "yesterday")) {
        time_t now = time(NULL);
        struct tm *tm_now = localtime(&now);
        tm_now->tm_mday -= 1;
        mktime(tm_now); // Normalize the date
        strftime(request->converted_date, BUFFER_SIZE, "%Y-%m-%d", tm_now);
    } else {
        sprintf(request->converted_date, "Invalid date format");
    }
    
    return NULL;
}

// Function to handle user input
void* input_handler(void* arg) {
    DateRequest* request = (DateRequest*)arg;

    printf("Enter a natural language date (e.g., 'today', 'tomorrow', 'yesterday'): ");
    fgets(request->natural_date, BUFFER_SIZE, stdin);
    request->natural_date[strcspn(request->natural_date, "\n")] = 0; // Remove newline character
    
    return NULL;
}

// Function to display converted date
void* output_handler(void* arg) {
    DateRequest* request = (DateRequest*)arg;
    sleep(2); // Simulate some delay in processing
    printf("Converted Date: %s\n", request->converted_date);
    return NULL;
}

int main() {
    pthread_t input_thread, conversion_thread, output_thread;
    DateRequest request;

    // Start the input thread to listen for user input
    pthread_create(&input_thread, NULL, input_handler, (void*)&request);
    pthread_join(input_thread, NULL); // Wait for input before proceeding

    // Start the conversion thread
    pthread_create(&conversion_thread, NULL, convert_date, (void*)&request);
    pthread_join(conversion_thread, NULL); // Wait for conversion to complete

    // Start the output thread to display the result
    pthread_create(&output_thread, NULL, output_handler, (void*)&request);
    pthread_join(output_thread, NULL); // Wait for output to complete

    return 0;
}