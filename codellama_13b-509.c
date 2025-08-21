//Code Llama-13B DATASET v1.0 Category: Database querying ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[20];
  char description[100];
  int level;
  int experience;
} monster;

typedef struct {
  char name[20];
  int level;
  int experience;
} hero;

int main() {
  monster m1 = {.name = "Goblin", .description = "Small, green creature", .level = 1, .experience = 10};
  monster m2 = {.name = "Orc", .description = "Large, ugly creature", .level = 2, .experience = 20};
  monster m3 = {.name = "Troll", .description = "Giant, gruesome creature", .level = 3, .experience = 30};
  monster m4 = {.name = "Dragon", .description = "Fiery, scaly creature", .level = 4, .experience = 40};
  monster m5 = {.name = "Dragon King", .description = "The most powerful creature", .level = 5, .experience = 50};

  hero h1 = {.name = "Sir John", .level = 1, .experience = 100};
  hero h2 = {.name = "Lady Jane", .level = 2, .experience = 200};
  hero h3 = {.name = "Sir William", .level = 3, .experience = 300};
  hero h4 = {.name = "Lady Elizabeth", .level = 4, .experience = 400};
  hero h5 = {.name = "Sir Edward", .level = 5, .experience = 500};

  // Print the heroes and monsters
  printf("Heroes:\n");
  printf("%s - Level %d, Experience %d\n", h1.name, h1.level, h1.experience);
  printf("%s - Level %d, Experience %d\n", h2.name, h2.level, h2.experience);
  printf("%s - Level %d, Experience %d\n", h3.name, h3.level, h3.experience);
  printf("%s - Level %d, Experience %d\n", h4.name, h4.level, h4.experience);
  printf("%s - Level %d, Experience %d\n", h5.name, h5.level, h5.experience);
  printf("\nMonsters:\n");
  printf("%s - Level %d, Experience %d\n", m1.name, m1.level, m1.experience);
  printf("%s - Level %d, Experience %d\n", m2.name, m2.level, m2.experience);
  printf("%s - Level %d, Experience %d\n", m3.name, m3.level, m3.experience);
  printf("%s - Level %d, Experience %d\n", m4.name, m4.level, m4.experience);
  printf("%s - Level %d, Experience %d\n", m5.name, m5.level, m5.experience);

  // Print the heroes and monsters in a medieval style
  printf("\nHeroes:\n");
  printf("-----------------\n");
  printf("| %s | Level %d | Experience %d |\n", h1.name, h1.level, h1.experience);
  printf("| %s | Level %d | Experience %d |\n", h2.name, h2.level, h2.experience);
  printf("| %s | Level %d | Experience %d |\n", h3.name, h3.level, h3.experience);
  printf("| %s | Level %d | Experience %d |\n", h4.name, h4.level, h4.experience);
  printf("| %s | Level %d | Experience %d |\n", h5.name, h5.level, h5.experience);
  printf("-----------------\n");
  printf("\nMonsters:\n");
  printf("-----------------\n");
  printf("| %s | Level %d | Experience %d |\n", m1.name, m1.level, m1.experience);
  printf("| %s | Level %d | Experience %d |\n", m2.name, m2.level, m2.experience);
  printf("| %s | Level %d | Experience %d |\n", m3.name, m3.level, m3.experience);
  printf("| %s | Level %d | Experience %d |\n", m4.name, m4.level, m4.experience);
  printf("| %s | Level %d | Experience %d |\n", m5.name, m5.level, m5.experience);
  printf("-----------------\n");

  return 0;
}