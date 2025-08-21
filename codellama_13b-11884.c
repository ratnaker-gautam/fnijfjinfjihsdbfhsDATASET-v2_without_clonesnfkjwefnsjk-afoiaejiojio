//Code Llama-13B DATASET v1.0 Category: Text to Morse code conversion ; Style: curious
#include <stdio.h>
  #include <string.h>

  int main() {
    char text[100];
    char morse[100];
    char *ptr;
    int i;

    printf("Enter a text to convert to Morse code: ");
    scanf("%99[^\n]%*c", text);

    ptr = text;
    i = 0;
    while (*ptr != '\0') {
      switch (*ptr) {
        case 'a':
          strcpy(morse + i, ".-");
          break;
        case 'b':
          strcpy(morse + i, "-...");
          break;
        case 'c':
          strcpy(morse + i, "-.-.");
          break;
        case 'd':
          strcpy(morse + i, "-..");
          break;
        case 'e':
          strcpy(morse + i, ".");
          break;
        case 'f':
          strcpy(morse + i, "..-.");
          break;
        case 'g':
          strcpy(morse + i, "--.");
          break;
        case 'h':
          strcpy(morse + i, "....");
          break;
        case 'i':
          strcpy(morse + i, "..");
          break;
        case 'j':
          strcpy(morse + i, ".---");
          break;
        case 'k':
          strcpy(morse + i, "-.-");
          break;
        case 'l':
          strcpy(morse + i, ".-..");
          break;
        case 'm':
          strcpy(morse + i, "--");
          break;
        case 'n':
          strcpy(morse + i, "-.");
          break;
        case 'o':
          strcpy(morse + i, "---");
          break;
        case 'p':
          strcpy(morse + i, ".--.");
          break;
        case 'q':
          strcpy(morse + i, "--.-");
          break;
        case 'r':
          strcpy(morse + i, ".-.");
          break;
        case 's':
          strcpy(morse + i, "...");
          break;
        case 't':
          strcpy(morse + i, "-");
          break;
        case 'u':
          strcpy(morse + i, "..-");
          break;
        case 'v':
          strcpy(morse + i, "...-");
          break;
        case 'w':
          strcpy(morse + i, ".--");
          break;
        case 'x':
          strcpy(morse + i, "-..-");
          break;
        case 'y':
          strcpy(morse + i, "-.--");
          break;
        case 'z':
          strcpy(morse + i, "--..");
          break;
        case '1':
          strcpy(morse + i, ".----");
          break;
        case '2':
          strcpy(morse + i, "..---");
          break;
        case '3':
          strcpy(morse + i, "...--");
          break;
        case '4':
          strcpy(morse + i, "....-");
          break;
        case '5':
          strcpy(morse + i, ".....");
          break;
        case '6':
          strcpy(morse + i, "-....");
          break;
        case '7':
          strcpy(morse + i, "--...");
          break;
        case '8':
          strcpy(morse + i, "---..");
          break;
        case '9':
          strcpy(morse + i, "----.");
          break;
        case '0':
          strcpy(morse + i, "-----");
          break;
        default:
          strcpy(morse + i, "");
      }
      ptr++;
      i += strlen(morse + i);
    }

    printf("The Morse code for the text is: %s\n", morse);

    return 0;
  }