//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: medieval
// Scrolls and Parchments: A C Syntax Parsing Example in Medieval Style

// Hear ye! A plea from the royal court:
// We seek a scribe to decipher ancient texts—
// C syntax, a tongue spoken by machines.

// Take up thy quill and parchment fair,
// And let us embark on this noble quest.
// We shall summon the compiler's aid,
// To give our words life and breath.

#include <stdio.h>
#include <stdlib.h>

// A scroll to hold the ancient runes
char *scroll;

// A scribe to guide our parsing
int index = 0;

// A jester to keep us amused
int errors = 0;

// A tapestry to weave the syntax
int lineNumber = 1;

// The Great Hall of Control Flow
void parse() {
  // Begin by seeking the start of a statement
  while (scroll[index] == ' ' || scroll[index] == '\t') {
    index++;
  }

  // If the scroll ends, return to the castle
  if (scroll[index] == '\0') {
    return;
  }

  // Now, attend to the statement's form
  switch (scroll[index]) {
  case '{':
    // A brace, it marks a block of code
    index++;
    parseBlock();
    break;
  case ';':
    // A semicolon, it ends a command
    index++;
    break;
  case '\n':
    // A newline, it separates lines
    index++;
    lineNumber++;
    break;
  default:
    // Alas, a symbol we know not
    jester("Unknown symbol", lineNumber);
  }

  // Continue parsing until the scroll is empty
  parse();
}

// A grand hall for parsing blocks of code
void parseBlock() {
  while (scroll[index] != '}') {
    parse();
  }

  // Exiting the block, seek the next command
  if (scroll[index] == '}') {
    index++;
  } else {
    jester("Missing closing brace", lineNumber);
  }
}

// A jester's tale of woe
void jester(char *message, int line) {
  errors++;
  printf("Halt! Thou hast erred at line %d: %s\n", line, message);
}

// The royal seal of approval
int main() {
  // Fetch the scroll from the depths of the castle
  scroll = "int main() {\n  printf(\"Hello, world!\");\n  return 0;\n}";

  // Summon the scribe to decipher the scroll
  parse();

  // If no errors were encountered, rejoice!
  if (errors == 0) {
    printf("Huzzah! The syntax is correct!\n");
  } else {
    // Alas, the scribe has failed in his task
    printf("Woe is me! %d errors were found.\n", errors);
  }

  // Return to the castle, our duty fulfilled
  return 0;
}