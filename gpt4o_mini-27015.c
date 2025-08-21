//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_INPUT_SIZE 256
#define MAX_DATE_SIZE 11
#define MAX_MONTH_SIZE 20

void clear_buffer() {
    while (getchar() != '\n');
}

void print_welcome_message() {
    printf("\nWelcome to the Paranoid Natural Language Date Converter!\n");
    printf("Enter dates in natural language format, but beware!\n");
    printf("Your inputs may be scrutinized more than you expect!\n\n");
}

int is_valid_date(const char *date_str) {
    if (strlen(date_str) < 10) return 0; // Minimum length for dates like "01-01-2000"

    // Format: DD-MM-YYYY
    if (date_str[2] != '-' || date_str[5] != '-') return 0;
    
    // Validate day
    char day[3] = {date_str[0], date_str[1], '\0'};
    char month[3] = {date_str[3], date_str[4], '\0'};
    char year[5] = {date_str[6], date_str[7], date_str[8], date_str[9], '\0'};

    int d = atoi(day);
    int m = atoi(month);
    int y = atoi(year);

    if (d < 1 || d > 31 || m < 1 || m > 12 || y < 1) return 0;

    // Simple month day validation (not accounting for leap years)
    int days_per_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d > days_per_month[m]) return 0;

    return 1;
}

void convert_date(const char *date_str) {
    if (!is_valid_date(date_str)) {
        printf("I cannot trust this date: %s. Double-check and try again!\n", date_str);
        return;
    }

    // Extract components if trust can be established
    char day[3] = {date_str[0], date_str[1], '\0'};
    char month[3] = {date_str[3], date_str[4], '\0'};
    char year[5] = {date_str[6], date_str[7], date_str[8], date_str[9], '\0'};

    int d = atoi(day);
    int m = atoi(month);
    int y = atoi(year);
    
    // Now let's translate these into a more paranoid friendly output
    static const char *months[] = {
        "January", "February", "March", "April", "May", "June", 
        "July", "August", "September", "October", "November", "December"
    };

    // Be suspicious of formatting
    printf("Hmm... it looks like you've entered a date: %s-%s-%s\n", day, month, year);
    printf("If I trust you correctly, this translates to: %d %s, %d.\n", d, months[m - 1], y);
}

int main() {
    char input[MAX_INPUT_SIZE];

    print_welcome_message();
    
    while (1) {
        printf("Enter a date (format: DD-MM-YYYY) or 'exit' to leave: ");
        fgets(input, MAX_INPUT_SIZE, stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        if (strcasecmp(input, "exit") == 0) {
            printf("Exiting... Do take care of your dates!\n");
            break;
        }

        // Convert the date
        convert_date(input);
        
        printf("\nPlease remember: keep your dates legitimate!\n");
    }

    return 0;
}