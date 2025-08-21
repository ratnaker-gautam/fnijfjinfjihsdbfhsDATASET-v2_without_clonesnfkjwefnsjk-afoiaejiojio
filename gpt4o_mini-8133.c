//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_SIZE 100

void get_current_date(char* buffer) {
    time_t t = time(NULL);
    struct tm* tm_info = localtime(&t);
    
    strftime(buffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
}

void convert_natural_language_date(const char* input_date) {
    struct tm tm = {0};
    char* format = "%B %d, %Y";  // Example format: "January 01, 2023"

    if (strptime(input_date, format, &tm) == NULL) {
        printf("😱 Oh no! I couldn't understand the date format you provided: \"%s\"\n", input_date);
        return;
    }

    // do something with the parsed date
    char processed_date[26];
    strftime(processed_date, sizeof(processed_date), "%Y-%m-%d", &tm);
    
    printf("🎉 You've given me: \"%s\", and I've transformed it into: \"%s\"!\n", input_date, processed_date);
}

void menu() {
    printf("🌟 Welcome to the Natural Language Date Converter! 🌟\n");
    printf("Type 'exit' to quit at any time.\n\n");
    
    while (1) {
        char input[MAX_INPUT_SIZE];
        printf("Please enter a date (e.g., 'January 01, 2023'): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("🔚 Exiting the program! Have a splendid day! 🌈\n");
            break;
        }

        convert_natural_language_date(input);
    }
}

int main() {
    char current_date[26];
    
    get_current_date(current_date);
    printf("🗓️ Current Date and Time: %s 🕒\n\n", current_date);
    
    menu();
    return 0;
}