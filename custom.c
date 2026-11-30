#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PRINTABLE_SPACE 24
#define MARGIN 1
#define SENTENCE_SIZE                                                          \
  (28 + 1) // here + 1 is the \0 NULL terminator (Thanks ASAN)

char *top = "  ________________________\n"
            " /                        \\\n";
// char* sentence = " |     OMG IT MIGU !      |\n";
char *bottom = " \\                        /\n"
               "  ------------------------\n"
               "      	     \\\n"
               "      	      \\\n"
               "               \\   {^>-------,<<^\\\n"
               "                \\  /::::::::`=\\¨::\\\n"
               "       	          . :|  \\|  \\::\\: :\\\n"
               "                 / \\:| > ` < \\:|\\:: |\n"
               "             	{::|/ \\  ◹.   \\| \\ :|\n"
               "              	\\.`|   `````````  \\.|\n"
               "              	 \\`|               \\|\n"
               "              	  \\|                `\n"
               "              	   `\n";

char *sentence;
size_t number_of_sentences = 0;
void miku_say(char *sentence);

void format_string(char *src, int size, int margin);

int main(int argc, char **argv) {
  //	printf("%d args, args : \n", argc);
  //	for (int i = 0; i < argc; i++) {
  //		printf("\t arg %d : %s\n", i, argv[i]);
  //	}
  //	printf("\n\n");
  // format_string(sentence, "     OMG IT MIGU !      ",  PRINTABLE_SPACE,
  // MARGIN);
  if (argc != 2) {
    format_string("OMG IT MIGU !", PRINTABLE_SPACE, MARGIN);
  } else {
    format_string(argv[1], PRINTABLE_SPACE, MARGIN);
  }
  miku_say(sentence);
  return 0;
}
// "     OMG IT MIGU !      "
void miku_say(char *sentence) {
  printf("%s", top);
  for (size_t i = 0; i < number_of_sentences; i++) {
    printf("%s", sentence + (i * SENTENCE_SIZE));
  }
  // printf("%s", sentence);
  printf("%s", bottom);
}

void format_string(char *src, int size, int margin) {
  char *start_string = " |";
  char *end_string = "|\n";
  char *margin_char = " ";

  // char* buf = malloc(PRINTABLE_SPACE * sizeof(char));
  char *buf =
      malloc(((strlen(src) / PRINTABLE_SPACE) * SENTENCE_SIZE + SENTENCE_SIZE) *
             sizeof(char));
  size_t copied_char = 0;
  do {
    // Init of the first segment of string which is always the same
    // strncpy(buf + number_of_sentences * SENTENCE_SIZE * sizeof(char),
    // start_string, strlen(start_string));
    printf("tour %zu, src = \"%s\"\n", number_of_sentences, src);
    strcpy(buf + (number_of_sentences * SENTENCE_SIZE * sizeof(char)),
           start_string);
    copied_char += strlen(start_string);
    for (int i = 0; i < margin; i++) {
      // strncpy(buf + strlen(buf) + (number_of_sentences * SENTENCE_SIZE *
      // sizeof(char)), margin_char, sizeof(char));
      strcpy(buf + strlen(buf) +
                 (number_of_sentences * SENTENCE_SIZE * sizeof(char)),
             margin_char);
    }
    size -= margin;
    copied_char += margin;
    size_t spacing_left;
    size_t spacing_right;
    if (strlen(src) < (size_t)(size - margin)) {
      spacing_left = ((size - margin - strlen(src)) / 2);
      spacing_right = ((size - margin - strlen(src)) / 2 + (strlen(src) % 2));
      if (!(size - margin - strlen(src)) % 2)
        spacing_left = spacing_right;
      for (size_t i = 0; i < spacing_left; i++) {
        // strncpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE *
        // sizeof(char), margin_char, sizeof(char));
        strcpy(buf + strlen(buf) +
                   number_of_sentences * SENTENCE_SIZE * sizeof(char),
               margin_char);
        copied_char++;
      }
    }
    // Init of the first segment of string which is always the same

    strncpy(
        buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char),
        src,
        ((size_t)size > strlen(src) ? (strlen(src) + 1) : (size_t)(size + 1)));
    copied_char += size;
    char *null = "\0";
    strcpy(buf + strlen(buf) +
               number_of_sentences * SENTENCE_SIZE * sizeof(char),
           null);
    for (size_t i = 0; i < spacing_right; i++) {
      // strncpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE *
      // sizeof(char), margin_char, sizeof(char));
      strcpy(buf + strlen(buf) +
                 number_of_sentences * SENTENCE_SIZE * sizeof(char),
             margin_char);
      copied_char++;
    }
    for (int i = 0; i < margin; i++) {
      // strncpy(buf + strlen(buf) + (number_of_sentences * SENTENCE_SIZE *
      // sizeof(char)), margin_char, sizeof(char));
      strcpy(buf + strlen(buf) +
                 (number_of_sentences * SENTENCE_SIZE * sizeof(char)),
             margin_char);
    }
    // Apenning of end of string which is always the same
    // strncpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE *
    // sizeof(char), end_string, strlen(end_string));
    strcpy(buf + strlen(buf) +
               number_of_sentences * SENTENCE_SIZE * sizeof(char),
           end_string);
    number_of_sentences++;
    copied_char += strlen(end_string);
    // printf("goal = %zu\ncopied_char = %zu\n",
    //        (((strlen(src) / (SENTENCE_SIZE - 1)) * (SENTENCE_SIZE - 1) +
    //          (SENTENCE_SIZE - 1))),
    //        copied_char);
  } while (((strlen(src) / (SENTENCE_SIZE - 1)) * (SENTENCE_SIZE - 1) +
            (SENTENCE_SIZE - 1)) > copied_char);

  sentence = buf;
}
