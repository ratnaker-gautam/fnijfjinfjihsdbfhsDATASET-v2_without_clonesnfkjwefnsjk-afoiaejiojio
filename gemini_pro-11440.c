//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Romeo and Juliet, a tale of forbidden love
// Let's use bitwise operations to express their plight

// Define the Montagues and Capulets
#define Montagues 0x01
#define Capulets  0x02

// Define Romeo and Juliet
#define Romeo     0x04
#define Juliet    0x08

// Define the friar
#define Friar     0x10

// Define the potion
#define Potion    0x20

// Define the poison
#define Poison    0x40

// Define the death
#define Death     0x80

int main() {
  // Romeo and Juliet meet at the masquerade ball
  int RomeoAndJuliet = Romeo | Juliet;

  // But their families are sworn enemies
  int MontagueAndCapulet = Montagues | Capulets;

  // The friar tries to help them
  int RomeoAndFriar = Romeo | Friar;

  // He gives Juliet a potion to make her appear dead
  int JulietAndPotion = Juliet | Potion;

  // But Romeo thinks she's really dead
  int RomeoAndDeath = Romeo | Death;

  // Juliet awakens from her potion-induced slumber
  int JulietAndPoison = Juliet | Poison;

  // But it's too late for Romeo
  int RomeoAndJulietAndDeath = RomeoAndJuliet | Death;

  // The Montagues and Capulets are finally reconciled
  int MontaguesAndCapuletsAndFriar = MontagueAndCapulet | Friar;

  // But it's too late for Romeo and Juliet
  int RomeoAndJulietAndDeathAndMontaguesAndCapuletsAndFriar = RomeoAndJulietAndDeath | MontaguesAndCapuletsAndFriar;

  // Print the tragic tale
  printf("Romeo and Juliet, a tale of forbidden love:\n");
  printf("Romeo: %d\n", Romeo);
  printf("Juliet: %d\n", Juliet);
  printf("Montagues: %d\n", Montagues);
  printf("Capulets: %d\n", Capulets);
  printf("Friar: %d\n", Friar);
  printf("Potion: %d\n", Potion);
  printf("Poison: %d\n", Poison);
  printf("Death: %d\n", Death);
  printf("Romeo and Juliet: %d\n", RomeoAndJuliet);
  printf("Montagues and Capulets: %d\n", MontagueAndCapulet);
  printf("Romeo and Friar: %d\n", RomeoAndFriar);
  printf("Juliet and Potion: %d\n", JulietAndPotion);
  printf("Romeo and Death: %d\n", RomeoAndDeath);
  printf("Juliet and Poison: %d\n", JulietAndPoison);
  printf("Romeo and Juliet and Death: %d\n", RomeoAndJulietAndDeath);
  printf("Montagues and Capulets and Friar: %d\n", MontaguesAndCapuletsAndFriar);
  printf("Romeo and Juliet and Death and Montagues and Capulets and Friar: %d\n", RomeoAndJulietAndDeathAndMontaguesAndCapuletsAndFriar);

  return 0;
}