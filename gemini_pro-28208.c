//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdbool.h>
#include <stdio.h>

struct Romeo {
  char *name;
  int age;
  bool poisoned;
};

struct Juliet {
  char *name;
  int age;
  bool stabbed;
};

void declare_love(struct Romeo *romeo, struct Juliet *juliet) {
  if (romeo->poisoned || juliet->stabbed) {
    printf("Too late, my love.\n");
    return;
  }
  printf("O Romeo, Romeo! wherefore art thou Romeo?\n");
  printf("Deny thy father and refuse thy name;\n");
  printf("Or, if thou wilt not, be but sworn my love,\n");
  printf("And I'll no longer be a Capulet.\n");
}

void die_tragically(struct Romeo *romeo, struct Juliet *juliet) {
  if (romeo->poisoned && juliet->stabbed) {
    printf("O, happy dagger! This is thy sheath;\n");
    printf("There rust, and let me die.\n");
  }
  if (romeo->poisoned) {
    printf("Thus with a kiss, I die.\n");
  }
  if (juliet->stabbed) {
    printf("O happy blade! This is thy sheath;\n");
    printf("There rust, and let me die.\n");
  }
}

int main() {
  struct Romeo romeo = {"Romeo", 16, false};
  struct Juliet juliet = {"Juliet", 14, false};

  declare_love(&romeo, &juliet);

  romeo.poisoned = true;
  juliet.stabbed = true;

  die_tragically(&romeo, &juliet);

  return 0;
}