//Gemma-7B DATASET v1.0 Category: Unit converter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define TY_ROMEO 1
#define TY_JULIET 2

typedef struct {
  char name[20];
  int type;
  float money;
  struct friend* friends;
} PERSON;

typedef struct {
  PERSON* owner;
  char item[20];
  int quantity;
} ITEM;

void main() {
  // Create two characters: Romeo and Juliet
  PERSON* romeo = malloc(sizeof(PERSON));
  strcpy(romeo->name, "Romeo");
  romeo->type = TY_ROMEO;
  romeo->money = 100.0f;

  PERSON* juliet = malloc(sizeof(PERSON));
  strcpy(juliet->name, "Juliet");
  juliet->type = TY_JULIET;
  juliet->money = 200.0f;

  // Create a few items
  ITEM* apple = malloc(sizeof(ITEM));
  apple->owner = romeo;
  strcpy(apple->item, "Apple");
  apple->quantity = 5;

  ITEM* orange = malloc(sizeof(ITEM));
  orange->owner = juliet;
  strcpy(orange->item, "Orange");
  orange->quantity = 10;

  // Print their information
  printf("**Romeo:**\n");
  printf("Name: %s\n", romeo->name);
  printf("Type: %d\n", romeo->type);
  printf("Money: %.2f\n", romeo->money);

  printf("\n**Juliet:**\n");
  printf("Name: %s\n", juliet->name);
  printf("Type: %d\n", juliet->type);
  printf("Money: %.2f\n", juliet->money);

  printf("\n**Items:**\n");
  printf("Apple: %d\n", apple->quantity);
  printf("Orange: %d\n", orange->quantity);

  // Free memory
  free(romeo);
  free(juliet);
  free(apple);
  free(orange);

  return 0;
}