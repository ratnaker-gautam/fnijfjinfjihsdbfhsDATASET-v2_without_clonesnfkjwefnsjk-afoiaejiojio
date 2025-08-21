//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: surrealist
// In the labyrinthine alleys of subconscious expenditure, a surreal expense tracker unfurls.

#include <stdio.h>
#include <stdlib.h>

typedef struct {
  char *description;  // A cryptic whisper of the purchase's essence
  double amount;       // A numerical chimera dancing in a distorted realm
  int quantity;       // A surrealist ballet of items, their presence both palpable and intangible
} Expense;

int main() {
  // A phantasmagoric array of expenses, suspended in the void of memory
  Expense expenses[] = {
    {
      .description = "An assemblage of ethereal moonstones and celestial dust",
      .amount = 0.12345,
      .quantity = 27
    },
    {
      .description = "A symphony of cosmic colors, painted by a brush of starlight",
      .amount = 999999999.99,
      .quantity = 1
    },
    {
      .description = "A timepiece that measures the ebbing and flowing of dreams",
      .amount = 0.0000000001,
      .quantity = 2
    }
  };

  // A celestial scrivener, etching expenses into the ethereal expanse
  printf("**The Codex of Surreal Expenses**\n");

  // A celestial troupe of expenses, performing a surrealist charade
  for (int i = 0; i < 3; i++) {
    printf(
      "Expense %d: %s (%.2lf x %d = %.2lf)\n",
      i + 1,
      expenses[i].description,
      expenses[i].amount,
      expenses[i].quantity,
      expenses[i].amount * expenses[i].quantity
    );
  }

  // A vortex of expenditure, spiraling into the depths of the surreal
  printf("Your total surreal expenditure: %.2lf\n",
         expenses[0].amount * expenses[0].quantity +
           expenses[1].amount * expenses[1].quantity +
           expenses[2].amount * expenses[2].quantity);

  return 0;

  // The surrealist curtain falls, concealing the expenses in the shadows of the subconscious
}