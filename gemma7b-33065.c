//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: relaxed
ctext_to_ascii(char c)
{
    switch (c)
    {
        case 'a':
            return 97;
        case 'b':
            return 98;
        case 'c':
            return 99;
        case 'd':
            return 100;
        case 'e':
            return 101;
        case 'f':
            return 102;
        case 'g':
            return 103;
        case 'h':
            return 104;
        case 'i':
            return 105;
        case 'j':
            return 106;
        case 'k':
            return 107;
        case 'l':
            return 108;
        case 'm':
            return 109;
        case 'n':
            return 110;
        case 'o':
            return 111;
        case 'p':
            return 112;
        case 'q':
            return 113;
        case 'r':
            return 114;
        case 's':
            return 115;
        case 't':
            return 116;
        case 'u':
            return 117;
        case 'v':
            return 118;
        case 'w':
            return 119;
        case 'x':
            return 120;
        case 'y':
            return 121;
        case 'z':
            return 122;
        default:
            return -1;
    }
}

ascii_art_generator(char *text)
{
    int text_length = strlen(text);
    int i = 0;
    for (i = 0; i < text_length; i++)
    {
        char c = text[i];
        int ascii_value = ctext_to_ascii(c);
        draw_ascii_art(ascii_value);
    }
}

void draw_ascii_art(int ascii_value)
{
    switch (ascii_value)
    {
        case 97:
            printf("  /\n"
                   " | \n"
                   "  \ |\n");
            break;
        case 98:
            printf("   /\n"
                   "  | \n"
                   "   \__) \n");
            break;
        case 99:
            printf("    /\n"
                   "   | \n"
                   "    \__) \n");
            break;
        case 100:
            printf("     /\n"
                   "    | \n"
                   "     \__) \n");
            break;
        case 101:
            printf("      /\n"
                   "     | \n"
                   "      \__) \n");
            break;
        case 102:
            printf("       /\n"
                   "      | \n"
                   "       \__) \n");
            break;
        case 103:
            printf("        /\n"
                   "       | \n"
                   "        \__) \n");
            break;
        case 104:
            printf("         /\n"
                   "        | \n"
                   "         \__) \n");
            break;
        case 105:
            printf("          /\n"
                   "         | \n"
                   "          \__) \n");
            break;
        case 106:
            printf("           /\n"
                   "          | \n"
                   "           \__) \n");
            break;
        case 107:
            printf("            /\n"
                   "           | \n"
                   "            \__) \n");
            break;
        case 108:
            printf("             /\n"
                   "            | \n"
                   "             \__) \n");
            break;
        case 109:
            printf("              /\n"
                   "             | \n"
                   "              \__) \n");
            break;
        case 110:
            printf("               /\n"
                   "              | \n"
                   "               \__) \n");
            break;
        case 111:
            printf("                /\n"
                   "               | \n"
                   "                \__) \n");
            break;
        case 112:
            printf("                 /\n"
                   "                | \n"
                   "                 \__) \n");
            break;
        case 113:
            printf("                  /\n"
                   "                 | \n"
                   "                  \__) \n");
            break;
        case 114:
            printf("                   /\n"
                   "                  | \n"
                   "                   \__) \n");
            break;
        case 115:
            printf("                    /\n"
                   "                   | \n"
                   "                    \__) \n");
            break;
        case 116:
            printf("                     /\n"
                   "                    | \n"
                   "                     \__) \n");
            break;
        case 117:
            printf("                      /\n"
                   "                     | \n"
                   "                      \__) \n");
            break;
        case 118:
            printf("                       /\n"
                   "                      | \n"
                   "                       \__) \n");
            break;
        case 119:
            printf("                        /\n"
                   "                       | \n"
                   "                        \__) \n");
            break;
        case 120:
            printf("                         /\n"
                   "                        | \n"
                   "                         \__) \n");
            break;
        case 121:
            printf("                          /\n"
                   "                         | \n"
                   "                          \__) \n");
            break;
        case 122:
            printf("                           /\n"
                   "                          | \n"
                   "                           \__) \n");
            break;
        default:
            printf("Invalid character\n");
    }
}

int main()
{
    char text[] = "HELLO WORLD!";
    ascii_art_generator(text);

    return 0;
}