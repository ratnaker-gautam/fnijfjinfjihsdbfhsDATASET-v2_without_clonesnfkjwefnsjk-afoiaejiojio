//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: Dennis Ritchie
#define FILTERSZ1 32
#define FILTERSZ2 7
#define MINREPLACES  5
#define MAXREPLACES 12

// compile-time string filters
static char* filter1[] = {
  "cialis", "viagra", "rolex", "cheap", "buy", "watches",
  "cash", "money", "loans", "order", "free", "trial",
  "pills", "drugs", "insurance", "lottery", "meet", "singles",
  "earn", "make", "money", "fast", "click", "here"
};

static char* filter2[] = {
  ".com", ".net", ".org", ".info", ".biz", ".mobi",
  ".co", ".uk", ".ca", ".au", ".de", ".fr",
  ".es", ".it", ".nl", ".pl", ".ru", ".cz",
  ".sk", ".hu", ".ro", ".bg", ".gr", ".cy",
  ".mt", ".is", ".li", ".ch", ".at", ".be",
  ".dk", ".fi", ".no", ".se", ".ie", ".pt",
  ".lu", ".hr", ".si", ".ba", ".me", ".rs",
  ".mk", ".al", ".md", ".ua", ".by", ".kz",
  ".tj", ".tm", ".uz", ".kg", ".ge", ".am",
  ".az", ".tr", ".ir", ".iq", ".sa", ".ae",
  ".qa", ".bh", ".om", ".ye", ".jo", "sy",
  ".lb", "il", "ps", "eg", "ly", "tn",
  ".ma", ".dz", "mr", "sn", "gm", "gw",
  ".bf", "ne", "tg", "bj", "ml", "ci",
  ".gh", "ng", "td", "cf", "cg", "cd",
  ".ao", "ga", "cg", "cd", "ao", "zw",
  ".mz", "mw", "zm", "na", "bw", "ls",
  ".sz", "za", "mg", "km", "sc", "so"
};

int spamdetect(char* in) {
  int i, j, k, l, m, n, o;
  int f1 = FILTERSZ1;
  int f2 = FILTERSZ2;
  int repcount = 0;
  int repmax = 0;
  int repmin = 0;
  char* temp;
  char* temp2;

  for (i = 0; i < f1; i++) {
    for (j = 0; in[j] != '\0'; j++) {
      for (k = 0; filter1[i][k] != '\0'; k++) {
        if (in[j + k] != filter1[i][k]) break;
      }
      if (filter1[i][k] == '\0') {
        repcount++;
        if (repcount > repmax) repmax = repcount;
      }
    }
    repcount = 0;
  }

  for (l = 0; l < f2; l++) {
    for (m = 0; in[m] != '\0'; m++) {
      for (n = 0; filter2[l][n] != '\0'; n++) {
        if (in[m + n] != filter2[l][n]) break;
      }
      if (filter2[l][n] == '\0') {
        repcount++;
        if (repcount > repmax) repmax = repcount;
        if (repcount > MINREPLACES) {
          repmin = 1;
        }
      }
    }
    repcount = 0;
  }

  if (repmin == 1) {
    return 1;
  } else {
    return 0;
  }

  return 0;
}

int main(void) {
  char* in = "This is a spam message. It contains a lot of spammy words and phrases. Please do not click on any links or open any attachments. Thank you.";
  int result = spamdetect(in);

  if (result == 1) {
    printf("The message is spam.\n");
  } else {
    printf("The message is not spam.\n");
  }

  return 0;
}