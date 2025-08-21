//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_INPUT_LENGTH 100
#define NUM_MONTHS 12

enum {
    JANUARY = 0,
    FEBRUARY,
    MARCH,
    APRIL,
    MAY,
    JUNE,
    JULY,
    AUGUST,
    SEPTEMBER,
    OCTOBER,
    NOVEMBER,
    DECEMBER
};

struct {
    char *name;
    int length;
} month_names[NUM_MONTHS] = {
    {"January", 7},
    {"February", 9},
    {"March", 6},
    {"April", 6},
    {"May", 4},
    {"June", 5},
    {"July", 5},
    {"August", 7},
    {"September", 10},
    {"October", 8},
    {"November", 9},
    {"December", 9}
};

struct {
    char *name;
    int length;
} weekday_names[7] = {
    {"Sunday", 7},
    {"Monday", 7},
    {"Tuesday", 8},
    {"Wednesday", 10},
    {"Thursday", 9},
    {"Friday", 7},
    {"Saturday", 8}
};

int get_month(char *input) {
    for (int i = 0; i < NUM_MONTHS; i++) {
        if (strcasecmp(input, month_names[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int get_weekday(char *input) {
    for (int i = 0; i < 7; i++) {
        if (strcasecmp(input, weekday_names[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

int parse_date(char *input, int *year, int *month, int *day) {
    char *token = strtok(input, " ");
    if (token == NULL) {
        return -1;
    }
    if (strlen(token) < 4 || strlen(token) > 7) {
        return -1;
    }
    int yyyy = atoi(token);
    if (yyyy < 1000 || yyyy > 9999) {
        return -1;
    }
    *year = yyyy;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return -1;
    }
    int mm = get_month(token);
    if (mm == -1) {
        return -1;
    }
    *month = mm + 1;

    token = strtok(NULL, " ");
    if (token == NULL) {
        return -1;
    }
    int dd = atoi(token);
    if (dd < 1 || dd > 31) {
        return -1;
    }
    *day = dd;

    return 0;
}

void print_date(int year, int month, int day) {
    printf("%s ", weekday_names[get_weekday("Sunday")].name);
    printf("%d ", day);
    printf("%s ", month_names[month - 1].name);
    printf("%d\n", year);
}

int main() {
    char input[MAX_INPUT_LENGTH];
    printf("Enter a date (YYYY-MM-DD or DD/MM/YYYY or MM/DD/YYYY): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    int year, month, day;
    if (parse_date(input, &year, &month, &day) == 0) {
        print_date(year, month, day);
    } else {
        printf("Invalid date\n");
    }
    return 0;
}