//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 30
#define MAX_AMOUNT_LEN 10

struct item {
    char name[MAX_NAME_LEN];
    char date[MAX_NAME_LEN];
    char amount[MAX_AMOUNT_LEN];
};

int main() {
    FILE *fp;
    char ch;
    int count = 0;
    struct item items[MAX_ITEMS];

    fp = fopen("expenses.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (ch == '\n') {
            items[count].name[strcspn(items[count].name, "\n")] = '\0';
            items[count].date[strcspn(items[count].date, "\n")] = '\0';
            items[count].amount[strcspn(items[count].amount, "\n")] = '\0';
            count++;
        } else {
            strncat(items[count].name, &ch, 1);
            strncat(items[count].date, &ch, 1);
            strncat(items[count].amount, &ch, 1);
        }
    }

    fclose(fp);

    printf("Expense Tracker\n");
    printf("================\n");

    for (int i = 0; i < count; i++) {
        printf("%s - %s - %s\n", items[i].name, items[i].date, items[i].amount);
    }

    return 0;
}