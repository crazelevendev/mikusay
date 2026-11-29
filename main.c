#include <stdio.h>

char *top = "  ________________________\n"
            " /                        \\\n";

char *text = " |	OMG IT MIGU !     |\n";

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

void mikusay();

int main(int argc, char **argv) {
  //	printf("%d args, args : \n", argc);
  //	for (int i = 0; i < argc; i++) {
  //		printf("\t arg %d : %s\n", i, argv[i]);
  //	}
  //	printf("\n\n");
  mikusay();
  return 0;
}

void mikusay() {
  printf("%s", top);
  printf("%s", text);
  printf("%s", bottom);
}
