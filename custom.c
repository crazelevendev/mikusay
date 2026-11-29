#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define PRINTABLE_SPACE 24
#define MARGIN 1
#define SENTENCE_SIZE 28 + 1 // here + 1 is the \0 NULL terminator (Thanks ASAN)

char* top = "  ________________________\n"" /                        \\\n";
// char* sentence = " |     OMG IT MIGU !      |\n";
char* bottom= " \\                        /\n""  ------------------------\n""      	     \\\n""      	      \\\n""               \\   {^>-------,<<^\\\n""                \\  /::::::::`=\\¨::\\\n""       	          . :|  \\|  \\::\\: :\\\n""                 / \\:| > ` < \\:|\\:: |\n""             	{::|/ \\  ◹.   \\| \\ :|\n""              	\\.`|   `````````  \\.|\n""              	 \\`|               \\|\n""              	  \\|                `\n""              	   `\n";

char** sentence;
size_t number_of_sentences = 0;
void miku_say(char** sentence) ;

void format_string(char** dest, char *src, int size, int margin);

int main(int argc, char **argv) {
//	printf("%d args, args : \n", argc);
//	for (int i = 0; i < argc; i++) {
//		printf("\t arg %d : %s\n", i, argv[i]);
//	}
//	printf("\n\n");
    // format_string(sentence, "     OMG IT MIGU !      ",  PRINTABLE_SPACE, MARGIN);
	format_string(sentence, "OMG IT MIGU !",  PRINTABLE_SPACE, MARGIN);
	(void) argc;
	(void) argv;
	miku_say(sentence);
	return 0;
}
// "     OMG IT MIGU !      "
void miku_say(char** sentence) {
	printf("%s", top);
	// TODO : LOOP THROUGH PROCESSED SENTENCES
	for (size_t i = 0; i < number_of_sentences; i++) {
	    printf("%s",sentence[i * SENTENCE_SIZE]);
	}
	// printf("%s", sentence);
	printf("%s", bottom);
}

void format_string(char** dest, char *src, int size, int margin){

	char *start_string = " |";
	char* end_string = "|\n";
	char* margin_char = " ";

	// char* buf = malloc(PRINTABLE_SPACE * sizeof(char));
	char* buf = malloc(((strlen(src) / PRINTABLE_SPACE) * SENTENCE_SIZE + SENTENCE_SIZE)* sizeof(char));

	do {
        	// Init of the first segment of string which is always the same
        		//strncpy(buf + number_of_sentences * SENTENCE_SIZE * sizeof(char), start_string, strlen(start_string));
                printf("tour %zu, src = \"%s\"\n", number_of_sentences, src);
        		strcpy(buf + (number_of_sentences * SENTENCE_SIZE * sizeof(char)), start_string);
                for (int i = 0; i < margin; i++) {
                    //strncpy(buf + strlen(buf) + (number_of_sentences * SENTENCE_SIZE * sizeof(char)), margin_char, sizeof(char));
                    strcpy(buf + strlen(buf) + (number_of_sentences * SENTENCE_SIZE * sizeof(char)), margin_char);
                    size -= margin;
                }
                size_t spacing_left;
                size_t spacing_right;
                if (strlen(src) > (size_t)(size - margin)) {
                    spacing_left = (size - margin - margin % 2);
                    spacing_right = (size - margin - margin / 2);
                    if (!spacing_left) spacing_left = spacing_right;
                    for (size_t i = 0; i < spacing_left; i++) {
                        //strncpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char), margin_char, sizeof(char));
                        strcpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char), margin_char);
                    }
                }
        	// Init of the first segment of string which is always the same

                strncpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char), src, size);
                char* null = "\0";
                strcpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char), null);

    	// Apenning of end of string which is always the same
    	//strncpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char), end_string, strlen(end_string));
    	strcpy(buf + strlen(buf) + number_of_sentences * SENTENCE_SIZE * sizeof(char), end_string);
        number_of_sentences++;
	} while (strlen(src));

	memcpy(*dest, buf, sizeof(*buf));
}
