//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILTER_SIZE 100

typedef struct {
    int capacity;
    int level;
    char filter[FILTER_SIZE];
} Filter;

void init_filter(Filter* filter) {
    filter->capacity = FILTER_SIZE;
    filter->level = 0;
}

void add_to_filter(Filter* filter, char c) {
    if (filter->level < filter->capacity) {
        filter->filter[filter->level++] = c;
    }
}

void filter_water(Filter* filter, char water[100]) {
    int i;

    for (i = 0; i < filter->level; i++) {
        char c = filter->filter[i];
        if (c == 'C' || c == 'S' || c == 'F') {
            water[i] = ' '; // Replace contaminated character with space
        } else {
            water[i] = c;
        }
    }

    water[filter->level] = '\0'; // Add null terminator to end of filtered water
}

int main() {
    Filter filter;
    char contaminated_water[100];
    char clean_water[100];
    int i;

    init_filter(&filter);

    // Scavenge for filter materials
    add_to_filter(&filter, 'C');
    add_to_filter(&filter, 'S');
    add_to_filter(&filter, 'F');

    // Collect contaminated water from the river
    strcpy(contaminated_water, "The water of the river was murky and contaminated, filled with debris and unknown substances.\n");

    // Filter the water
    filter_water(&filter, contaminated_water);

    // Check the filtered water for any remaining contaminants
    for (i = 0; i < strlen(contaminated_water); i++) {
        if (contaminated_water[i] != ' ' && (contaminated_water[i] < 'A' || contaminated_water[i] > 'Z')) {
            printf("Filter failed: Contaminated character '%c' found in filtered water.\n", contaminated_water[i]);
            return 1;
        }
    }

    // The water is clean, drink up!
    strcpy(clean_water, "The filtered water was clear and refreshing.\n");
    printf("%s", clean_water);

    return 0;
}