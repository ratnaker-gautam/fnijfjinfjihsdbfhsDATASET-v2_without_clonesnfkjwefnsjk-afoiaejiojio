//GPT-4o-mini DATASET v1.0 Category: Natural Language Date Converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_LEN 100

typedef struct {
    char date_input[MAX_LEN];
    char formatted_date[MAX_LEN];
} DateData;

void* convert_day(void* arg) {
    DateData* data = (DateData*)arg;
    char day[3];
    
    // Extract day from input
    strncpy(day, data->date_input, 2);
    day[2] = '\0';
    
    // Convert day to int and format it (e.g. "1st", "2nd", "3rd")
    int day_num = atoi(day);
    const char* suffix = "th";

    if (day_num % 10 == 1 && day_num != 11) 
        suffix = "st";
    else if (day_num % 10 == 2 && day_num != 12)
        suffix = "nd";
    else if (day_num % 10 == 3 && day_num != 13)
        suffix = "rd";

    snprintf(data->formatted_date, MAX_LEN, "%d%s ", day_num, suffix);
    return NULL;
}

void* convert_month(void* arg) {
    DateData* data = (DateData*)arg;
    char month[3];
    static const char* month_names[] = {
        "January", "February", "March", "April", "May", "June", 
        "July", "August", "September", "October", "November", "December"
    };
    
    // Extract month from input
    strncpy(month, data->date_input + 3, 2);
    month[2] = '\0';
    
    // Convert month to int and get month name
    int month_num = atoi(month);
    if (month_num > 0 && month_num <= 12) {
        strcat(data->formatted_date, month_names[month_num - 1]);
        strcat(data->formatted_date, " ");
    }
    
    return NULL;
}

void* convert_year(void* arg) {
    DateData* data = (DateData*)arg;
    char year[5];
    
    // Extract year from input
    strncpy(year, data->date_input + 6, 4);
    year[4] = '\0';
    
    // Append year to formatted date
    strcat(data->formatted_date, year);
    return NULL;
}

int main() {
    DateData data;
    pthread_t threads[3];

    printf("Enter a date in format DD-MM-YYYY: ");
    fgets(data.date_input, sizeof(data.date_input), stdin);
    data.date_input[strcspn(data.date_input, "\n")] = 0; // Remove newline
    
    // Create threads for day, month, and year conversion
    pthread_create(&threads[0], NULL, convert_day, (void*)&data);
    pthread_create(&threads[1], NULL, convert_month, (void*)&data);
    pthread_create(&threads[2], NULL, convert_year, (void*)&data);

    // Wait for all threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Formatted date: %s\n", data.formatted_date);

    return 0;
}