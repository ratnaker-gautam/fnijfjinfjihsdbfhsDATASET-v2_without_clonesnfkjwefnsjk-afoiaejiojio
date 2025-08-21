//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <limits.h>
#define MAX_LEN 100
int main()
{
    char input[MAX_LEN];
    char output[MAX_LEN];
    char command[MAX_LEN];
    char item[MAX_LEN];
    char price[MAX_LEN];
    char date[MAX_LEN];
    int index;
    int total = 0;
    int i;
    char separator = ',';
    char *ptr;
    char *ptr1;
    char *ptr2;
    char *ptr3;
    char *ptr4;
    int line_num = 0;
    int n;

    printf("Enter the command: ");
    fgets(command, MAX_LEN, stdin);
    fgets(input, MAX_LEN, stdin);
    ptr = strtok(input, " ");
    ptr1 = strtok(NULL, " ");
    ptr2 = strtok(NULL, " ");
    ptr3 = strtok(NULL, " ");
    ptr4 = strtok(NULL, " ");
    if (strcmp(command, "add") == 0) {
        printf("Enter the item name: ");
        fgets(item, MAX_LEN, stdin);
        printf("Enter the price: ");
        fgets(price, MAX_LEN, stdin);
        printf("Enter the date: ");
        fgets(date, MAX_LEN, stdin);
        sprintf(output, "%s,%s,%s,%s,%d\n", item, price, date, ptr1, total);
        printf("%s", output);
        fflush(stdout);
    } else if (strcmp(command, "list") == 0) {
        printf("List of expenses:\n");
        printf("Item, Price, Date, Command, Total\n");
        ptr = strtok(input, " ");
        while (ptr!= NULL) {
            printf("%s,%s,%s,%s,%d\n", ptr, ptr1, ptr2, ptr3, total);
            ptr = strtok(NULL, " ");
        }
        printf("\n");
    } else if (strcmp(command, "exit") == 0) {
        printf("Exiting...\n");
    } else if (strcmp(command, "total") == 0) {
        printf("Total expenses: %d\n", total);
    } else {
        printf("Invalid command. Please try again.\n");
    }
    return 0;
}