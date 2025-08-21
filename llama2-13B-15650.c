//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_MAX_LENGTH 200
#define DAY_OF_WEEK_MAX_LENGTH 10

typedef struct {
    char day_of_week[DAY_OF_WEEK_MAX_LENGTH];
    char gratitude[GRATITUDE_MAX_LENGTH];
} gratitude_entry_t;

gratitude_entry_t current_entry;

void init_gratitude_entry(void) {
    strcpy(current_entry.day_of_week, "Sunday");
    strcpy(current_entry.gratitude, "");
}

void add_gratitude(const char *day, const char *gratitude) {
    strcpy(current_entry.day_of_week, day);
    strcpy(current_entry.gratitude, gratitude);
}

void display_gratitude(void) {
    printf("Today's Gratitude:\n");
    printf("Day: %s\n", current_entry.day_of_week);
    printf("Gratitude: %s\n", current_entry.gratitude);
}

int main(void) {
    init_gratitude_entry();

    while (1) {
        printf("Enter today's gratitude: ");
        char gratitude[GRATITUDE_MAX_LENGTH];
        fgets(gratitude, GRATITUDE_MAX_LENGTH, stdin);
        add_gratitude(current_entry.day_of_week, gratitude);

        display_gratitude();

        printf("Do you want to add more gratitude? (y/n): ");
        char input[2];
        scanf("%1s", input);

        if (input[0] == 'n') {
            break;
        }
    }

    return 0;
}