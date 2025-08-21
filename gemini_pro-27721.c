//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: Romeo and Juliet
// Fair Verona, a digital realm where love blooms and tragedy unfurls

// These lines evoke the prologue's opening, setting the stage for our digital tale.
#include <stdio.h>
#include <stdlib.h>

// Two noble families, locked in an ancient feud, their love forbidden by fate.
char *Montagues[] = {"Romeo", "Benvolio", "Mercutio"};
char *Capulets[] = {"Juliet", "Tybalt", "Paris"};

// A tome of forbidden love, containing the story's bittersweet chapters.
typedef struct Book {
  char *title;
  char **pages;
  int num_pages;
} Book;

// The star-crossed lovers, their words brought to life within the digital pages.
struct Book romeojuliet = {
  "Romeo and Juliet",
  (char *[]){
    "For never was a story of more woe\nThan this of Juliet and her Romeo.",
    "Two households, both alike in dignity,\nIn fair Verona, where we lay our scene.",
    "From forth the fatal loins of these two foes\nA pair of star-crossed lovers take their life.",
    "Doth thou not see how my lady love\nStands yonder, like a goddess, in the clouds?",
    "But wherefore art thou so sad, my Juliet?",
    "My only love, sprung from my only hate!",
    "A plague on both your houses!",
    "See what a scourge is laid upon thy hate,\nThat heaven finds means to kill thy joys with love.",
    "O happy dagger, this is thy sheath,\nWhere it must end its pilgrimage on earth.",
    "Thus with a kiss, I die.",
    "O true apothecary!\nThy drugs are quick.",
    "Thus love concludes its pilgrimage of life,\nLeaving the world no copy of its woe."
  },
  sizeof((char *[]){""}) / sizeof(char *)
};

// A function to turn the pages of our digital tome, revealing the love and tragedy within.
void readBook(Book *book) {
  printf("\n%s\n", book->title);
  for (int i = 0; i < book->num_pages; i++) {
    printf("%d. %s\n", i + 1, book->pages[i]);
  }
}

// A modern-day prologue, inviting the audience to witness the timeless tale unfold.
int main(void) {
  printf("\nFrom ancient Verona's streets to our digital realm,\nPrepare to witness a tale of love and loss.\n");
  
  // The reader chooses to delve into the forbidden love story.
  printf("\nWith trembling fingers, you open the digital tome...\n");
  readBook(&romeojuliet);

  // The tale ends, leaving its mark on the reader's heart.
  printf("\nThe last page turned, the digital tome closed,\nThe tale of Romeo and Juliet forever etched in your soul.\n\n");
  return 0;
}