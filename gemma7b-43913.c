//Gemma-7B DATASET v1.0 Category: Ebook reader ; Style: Alan Turing
#include <stdlib.h>
#include <string.h>

void main() {
  char book_contents[] = "A Tale of Two Cities";
  int book_length = strlen(book_contents);

  // Simulate Turing Machine
  int state = 0;
  char tape[book_length];
  memset(tape, 0, book_length);

  for (int i = 0; i < book_length; i++) {
    switch (state) {
      case 0:
        if (book_contents[i] == 'A' || book_contents[i] == 'a') {
          tape[i] = 1;
          state = 1;
        } else if (book_contents[i] == 'T') {
          state = 2;
        }
        break;
      case 1:
        if (book_contents[i] == 'C' || book_contents[i] == 'c') {
          tape[i] = 2;
          state = 2;
        } else if (book_contents[i] == 'A' || book_contents[i] == 'a') {
          state = 0;
        }
        break;
      case 2:
        if (book_contents[i] == 'T' || book_contents[i] == 't') {
          tape[i] = 3;
          state = 0;
        } else if (book_contents[i] == 'O' || book_contents[i] == 'o') {
          state = 0;
        }
        break;
    }
  }

  // Print Tape
  for (int i = 0; i < book_length; i++) {
    if (tape[i] == 1) {
      printf("A");
    } else if (tape[i] == 2) {
      printf("C");
    } else if (tape[i] == 3) {
      printf("T");
    } else {
      printf(" ");
    }
  }

  printf("\n");
  system("PAUSE");
}