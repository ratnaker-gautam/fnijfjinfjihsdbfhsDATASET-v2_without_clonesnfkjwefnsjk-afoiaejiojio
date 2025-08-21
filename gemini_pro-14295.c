//GEMINI-pro DATASET v1.0 Category: System boot optimizer ; Style: Romeo and Juliet
// A tale of woe and optimization

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Our tragic heroes
struct Montague {
  char *name;
  uint64_t sword_speed;
};

struct Capulet {
  char *name;
  uint64_t dagger_speed;
};

// Prologue
static void prologue(void) {
  printf("Two households, both alike in dignity,\n");
  printf("In fair Verona, where we lay our scene,\n");
  printf("From ancient grudge break to new mutiny,\n");
  printf("Where civil blood makes civil hands unclean.\n");
}

// Act I
static void act_i(void) {
  // Introduce Montagues
  struct Montague romeo = {"Romeo", 100};
  struct Montague mercutio = {"Mercutio", 120};
  struct Montague benvolio = {"Benvolio", 110};

  // Introduce Capulets
  struct Capulet juliet = {"Juliet", 90};
  struct Capulet tybalt = {"Tybalt", 130};
  struct Capulet nurse = {"Nurse", 80};

  // Set the stage for the fight
  printf("The Montagues and Capulets enter the square,\n");
  printf("Swords drawn and daggers bared in open air.\n");

  // Romeo and Juliet fall in love
  printf("But lo! A sight to make the angels weep,\n");
  printf("As Romeo and Juliet their vows would keep.\n");
}

// Act II
static void act_ii(void) {
  // Tybalt kills Mercutio
  printf("Tybalt, in a fit of rage unchained,\n");
  printf("Stabs Mercutio, leaving him in pain.\n");

  // Romeo kills Tybalt
  printf("Romeo, filled with grief and rage untold,\n");
  printf("Sends Tybalt's soul to the realms untold.\n");
}

// Act III
static void act_iii(void) {
  // Friar Laurence provides a plan
  printf("Friar Laurence, with wisdom deep,\n");
  printf("Proposes a plan to make the feuds sleep.\n");

  // Juliet takes the potion
  printf("Juliet, in love's sweet embrace,\n");
  printf("Drinks the potion, her heartbeat to chase.\n");

  // Romeo finds Juliet "dead"
  printf("Romeo, misled by what he sees,\n");
  printf("Believes Juliet's love has ceased.\n");
}

// Act IV
static void act_iv(void) {
  // Romeo takes his own life
  printf("Romeo, in despair, his heart now torn,\n");
  printf("Drinks a deadly poison, his life forlorn.\n");

  // Juliet awakens to find Romeo dead
  printf("Juliet, waking from her sleep so deep,\n");
  printf("Finds Romeo dead, and her heart does weep.\n");
}

// Act V
static void act_v(void) {
  // The families reconcile
  printf("The Montagues and Capulets, their feud now done,\n");
  printf("Reconcile in grief, their love begun.\n");
}

// Epilogue
static void epilogue(void) {
  printf("So ends the tale, a tragedy so grand,\n");
  printf("Of love and loss and fate's relentless hand.\n");
  printf("May this tale forever us remind,\n");
  printf("Of the folly of hate and the power of love's bind.\n");
}

// Curtain call
int main(void) {
  // Set the stage
  prologue();

  // Act I: The introduction
  act_i();

  // Act II: The battle
  act_ii();

  // Act III: The plan
  act_iii();

  // Act IV: The tragedy
  act_iv();

  // Act V: The reconciliation
  act_v();

  // Epilogue: The moral
  epilogue();

  return 0;
}