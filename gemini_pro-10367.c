//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This is a function to beautify the HTML code.
void beautify(char *html) {
  // This variable is used to store the index of the current character in the HTML code.
  int i = 0;
  // This variable is used to store the current line of the HTML code.
  char line[1024];
  // This variable is used to store the indentation level of the current line.
  int indent = 0;
  // This variable is used to store the output HTML code.
  char output[1024];
  // This variable is used to store the current tag.
  char tag[1024];
  // This variable is used to store the current attribute.
  char attribute[1024];
  // This variable is used to store the current value.
  char value[1024];
  // This is the main loop that iterates through the HTML code.
  while (html[i] != '\0') {
    // This is the switch statement that handles the different characters in the HTML code.
    switch (html[i]) {
      // This is the case for the '<' character.
      case '<':
        // This is the code that is executed when the '<' character is encountered.
        // This code gets the current tag.
        i++;
        int j = 0;
        while (html[i] != '>' && html[i] != '\0') {
          tag[j] = html[i];
          j++;
          i++;
        }
        tag[j] = '\0';
        // This code gets the current attribute.
        j = 0;
        while (html[i] != '=' && html[i] != '>' && html[i] != '\0') {
          attribute[j] = html[i];
          j++;
          i++;
        }
        attribute[j] = '\0';
        // This code gets the current value.
        j = 0;
        if (html[i] == '=') {
          i++;
          while (html[i] != '>' && html[i] != '\0') {
            value[j] = html[i];
            j++;
            i++;
          }
          value[j] = '\0';
        }
        // This code adds the current line to the output HTML code.
        sprintf(output, "%s%*s<%s", output, indent, "", tag);
        if (strlen(attribute) > 0) {
          sprintf(output, "%s %s=\"%s\"", output, attribute, value);
        }
        sprintf(output, "%s>\n", output);
        // This code increases the indentation level.
        indent++;
        break;
      // This is the case for the '>' character.
      case '>':
        // This is the code that is executed when the '>' character is encountered.
        // This code decreases the indentation level.
        indent--;
        // This code adds the current line to the output HTML code.
        sprintf(output, "%s%*s>\n", output, indent, "");
        break;
      // This is the case for the '\n' character.
      case '\n':
        // This is the code that is executed when the '\n' character is encountered.
        // This code adds a new line to the output HTML code.
        sprintf(output, "%s\n", output);
        break;
      // This is the case for the default character.
      default:
        // This is the code that is executed when the default character is encountered.
        // This code adds the current character to the output HTML code.
        sprintf(output, "%s%c", output, html[i]);
        break;
    }
    // This code increments the index of the current character in the HTML code.
    i++;
  }
  // This code prints the output HTML code.
  printf("%s", output);
}

// This is the main function.
int main() {
  // This variable is used to store the HTML code.
  char html[] = "<html>\n<head>\n<title>My Website</title>\n</head>\n<body>\n<h1>Hello, World!</h1>\n</body>\n</html>";
  // This code calls the beautify function to beautify the HTML code.
  beautify(html);
  return 0;
}