//MISTRAL-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define axiom "Once upon a time in a far away land..."
#define fortunes 10
#define fortune_length 80

typedef struct fortune {
 char str[fortune_length];
} fortune;

fortune *fortunes_array;

void setup_fortunes() {
 int i;
 fortune temp_fortune;

 fortunes_array = (fortune *)calloc(fortunes, sizeof(fortune));

 for (i = 0; i < fortunes; i++) {
 strcpy(temp_fortune.str, axiom);
 strcat(temp_fortune.str, "You will meet a ");

 switch (rand() % 6) {
 case 0: strcat(temp_fortune.str, "kind and generous king."); break;
 case 1: strcat(temp_fortune.str, "beautiful and clever queen."); break;
 case 2: strcat(temp_fortune.str, "wise and powerful sorcerer."); break;
 case 3: strcat(temp_fortune.str, "brave and noble knight."); break;
 case 4: strcat(temp_fortune.str, "happy and joyful jester."); break;
 case 5: strcat(temp_fortune.str, "lucky and prosperous merchant."); break;
 case 6: strcat(temp_fortune.str, "mysterious and fascinating dragon."); break;
 }

 strcat(temp_fortune.str, " who will grant you a great treasure.");
 strcat(temp_fortune.str, " Be happy and excited!");
 strcat(temp_fortune.str, "\n");

 fortunes_array[i] = temp_fortune;
 }
}

void print_fortune() {
 int index;
 index = rand() % fortunes;
 printf("%s", fortunes_array[index].str);
}

int main() {
 int choice;
 setup_fortunes();
 srand(time(NULL));

 printf("\nWelcome to the Happy Fortune Teller!\n");
 printf("Press Enter to receive your fortune...\n");
 getchar();

 for (;;) {
 print_fortune();
 printf("Do you want to try again? Press 1 or any other key to exit.\n");
 scanf("%d", &choice);

 if (choice == 1) {
 continue;
 } else {
 printf("Goodbye and have a wonderful day!\n");
 break;
 }
 }

 free(fortunes_array);
 return 0;
}