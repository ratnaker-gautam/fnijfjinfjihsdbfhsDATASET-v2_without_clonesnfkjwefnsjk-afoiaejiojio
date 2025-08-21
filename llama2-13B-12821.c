//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_COUNT 5
#define GRATITUDE_LENGTH 256

typedef struct {
    char date[20];
    char description[GRATITUDE_LENGTH];
} gratitude_entry_t;

gratitude_entry_t gratitudes[GRATITUDE_COUNT];
int current_index = 0;

void add_gratitude(const char *date, const char *description) {
    gratitudes[current_index].date[0] = '\0';
    strcpy(gratitudes[current_index].date, date);
    gratitudes[current_index].description[0] = '\0';
    strcpy(gratitudes[current_index].description, description);
    current_index++;
}

void display_gratitudes() {
    printf("--- Gratitude Log ---\n");
    for (int i = 0; i < current_index; i++) {
        printf("[%s] %s\n", gratitudes[i].date, gratitudes[i].description);
    }
    printf("\n");
}

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    // Initialize gratitude entries
    for (int i = 0; i < GRATITUDE_COUNT; i++) {
        gratitudes[i].date[0] = '\0';
        gratitudes[i].description[0] = '\0';
    }

    // Add gratitudes
    add_gratitude("Today", "I am grateful for my cozy home and a warm cup of tea.");
    add_gratitude("Yesterday", "I am grateful for my loving family and their support.");
    add_gratitude("Last Week", "I am grateful for my job and the opportunity to learn new skills.");
    add_gratitude("Last Month", "I am grateful for my friends and their kindness.");
    add_gratitude("Last Year", "I am grateful for my health and the ability to pursue my passions.");

    // Display gratitudes
    display_gratitudes();

    return 0;
}