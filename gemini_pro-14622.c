//GEMINI-pro DATASET v1.0 Category: Text to ASCII art generator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24

void print_art(char *art) {
  int width, height;
  char *line;

  // Get the width and height of the art
  width = strlen(art);
  height = 1;
  for (line = art; *line; line++) {
    if (*line == '\n')
      height++;
  }

  // Print the art
  for (line = art; *line; line++) {
    if (*line == '\n')
      printf("\n");
    else
      printf("%c", *line);
  }
}

int main() {
  char *art =
      "          .-~~\\_.-~~-._.-~~-._         .-~~`-._.-~~-._.-~~-_.-.        \n"
      "       .- ~ ~\\       '   '       ~ ~ -.      '   '     ' ~ ~  -.      \n"
      "     .~             ~ ~ ~ ~ ~         ~ ~ ~         ~ ~ ~ ~      ~.     \n"
      "    .~                 ~ ~ ~         ~ ~ ~         ~ ~ ~ ~         ~.    \n"
      "   /  ~ - ~~ ~  - ~             ~       ~             ~  - ~ ~  - ~  \   \n"
      "  /   .- ~ ~ - ~      ~         ~ ~     ~         ~      ~ - ~ - ~  -  \   \n"
      " /    ~             ~ -       ~ -   -      ~ -       ~             ~    \  \n"
      " |    '             ~ .       .~ - .      ~ .       ~             '    |  \n"
      " |       '           .~   ~.  /   ~   \.~   ~.           '        |   \n"
      " |         '       .- ~ .  |. ~~~ .  .|~.  ~ - .       '          |    \n"
      "  \        '      /      /  ' . ~'   \|      \  '      '        /     \n"
      "   '._    '     /       /   | . ~ . |'       \   '     '   _.'      \n"
      "      '-.~_     /    .- ~  |  ~ ~  |~ - ..   ~  '     _~-'          \n"
      "         '-.__.-~ _.--~     ~~. . ~~      ~-.__.-~-'                  \n"
      "                   '~ --.__.--~~"
      ;

  print_art(art);

  return 0;
}