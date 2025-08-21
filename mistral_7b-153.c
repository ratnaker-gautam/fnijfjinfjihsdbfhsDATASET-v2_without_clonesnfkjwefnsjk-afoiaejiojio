//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

typedef struct {
 int num;
 char str[10];
} NumStr;

NumStr numbers[51];

void print_number(int num) {
 int i;
 NumStr *number_ptr;

 number_ptr = &numbers[num];

 number_ptr->num = num;

 switch (num % 15) {
 case 0:
 strcpy(number_ptr->str, "Boom!");
 break;
 case 1:
 strcpy(number_ptr->str, "One ");
 break;
 case 2:
 strcpy(number_ptr->str, "Two ");
 break;
 case 3:
 strcpy(number_ptr->str, "Three ");
 break;
 case 4:
 strcpy(number_ptr->str, "Four ");
 break;
 case 5:
 strcpy(number_ptr->str, "Five ");
 break;
 case 6:
 strcpy(number_ptr->str, "Six ");
 break;
 case 7:
 strcpy(number_ptr->str, "Seven ");
 break;
 case 8:
 strcpy(number_ptr->str, "Eight ");
 break;
 case 9:
 strcpy(number_ptr->str, "Nine ");
 break;
 case 10:
 strcpy(number_ptr->str, "Ten ");
 break;
 case 11:
 strcpy(number_ptr->str, "Eleven");
 break;
 case 12:
 strcpy(number_ptr->str, "Twelve");
 break;
 case 13:
 strcpy(number_ptr->str, "Thirteen");
 break;
 case 14:
 strcpy(number_ptr->str, "Fourteen");
 break;
 default:
 strcpy(number_ptr->str, "Fifteen or more");
 }

 for (i = num % 10; i < 10; i++)
 putchar(' ');

 printf("%s", number_ptr->str);
 putchar('\n');
}

void print_numbers() {
 int i;

 for (i = 1; i <= 50; i++)
 print_number(i);
}

int main() {
 int i;

 printf("\033[2J"); // Clear terminal
 printf("\033[%d;%dH", 0, 0); // Move cursor to home position

 printf("Wow, look at this amazing program that prints numbers from 1 to 50 in a creative way!\n");
 printf("Get ready for a surprising experience!\n");
 printf("\n");
 print_numbers();

 return 0;
}