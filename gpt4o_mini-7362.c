//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>
#include <errno.h>

#define BUFFER_SIZE 256

void* process_input(void* arg);
void convert_date(const char* input_date, char* output_date);
int is_valid_date(const char* date_str);
void* read_input(void* arg);

typedef struct {
    char input[BUFFER_SIZE];
    char output[BUFFER_SIZE];
} date_conversion_t;

int main() {
    pthread_t input_thread;
    date_conversion_t date_conversion;
    date_conversion.output[0] = '\0'; // Initialize output as empty

    // Create a thread for reading input
    if (pthread_create(&input_thread, NULL, read_input, (void*)&date_conversion) != 0) {
        perror("Failed to create input thread");
        return EXIT_FAILURE;
    }

    // Main loop to process input concurrently
    while (1) {
        if (date_conversion.input[0] != '\0') {
            convert_date(date_conversion.input, date_conversion.output);
            printf("Converted Date: %s\n", date_conversion.output);
            date_conversion.input[0] = '\0'; // Reset input after processing
        }
        sleep(1); // Prevent busy waiting
    }

    // Wait for input thread to finish (it won't in this case)
    pthread_join(input_thread, NULL);
    
    return EXIT_SUCCESS;
}

void* read_input(void* arg) {
    date_conversion_t* dc = (date_conversion_t*)arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        printf("Enter a date (e.g., 'March 15, 2021' or '15-03-2021'): ");
        if (fgets(buffer, sizeof(buffer), stdin)) {
            // Remove newline character
            buffer[strcspn(buffer, "\n")] = 0; 
            if (is_valid_date(buffer)) {
                strcpy(dc->input, buffer); // Copy valid input to date_conversion
            } else {
                printf("Invalid date format. Please try again.\n");
            }
        }
    }

    return NULL;
}

void convert_date(const char* input_date, char* output_date) {
    struct tm tm = {0};
    char formatted_date[BUFFER_SIZE];

    // Check if input_date is in recognizable format
    if (strptime(input_date, "%B %d, %Y", &tm) != NULL ||
        strptime(input_date, "%d-%m-%Y", &tm) != NULL) {
            
        strftime(formatted_date, sizeof(formatted_date), "%Y-%m-%d", &tm);
        strcpy(output_date, formatted_date);
    } else {
        strcpy(output_date, "Error: Date format not recognized.");
    }
}

int is_valid_date(const char* date_str) {
    struct tm tm = {0};
    
    // Attempt to parse the date string into struct tm
    if (strptime(date_str, "%B %d, %Y", &tm) != NULL ||
        strptime(date_str, "%d-%m-%Y", &tm) != NULL) {
        return 1; // Valid date format
    }
    return 0; // Invalid date format
}