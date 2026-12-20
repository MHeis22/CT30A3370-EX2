//
// Author: Manu Heiskanen
// Date: 19.11.2026
//

// Source for strstr: https://stackoverflow.com/questions/12784766/check-substring-exists-in-a-string-in-c

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Source for getline buffers: https://c-for-dummies.com/blog/?p=1112
// I also used an LLM on the above source because the implementation in the source seemed dumb
// Prompt used: "Whats the smart way to allocate buffer size for getline? Is this smart? [code block from site]"
int read_and_print_file (FILE* file, char* word) {
    char *buffer = NULL;
    size_t bufsize = 0;
    ssize_t chars;

    while (1) {
        chars = getline(&buffer, &bufsize, file);

        // Check if ran out of file
        if (chars == -1) {
            free(buffer);
            return 0;
        }

        // Print the lines with "word" in them
        else if (strstr(buffer, word) != NULL) {
            printf("%s", buffer);
        }
    }
}

// Source used for command line arguments: https://www.geeksforgeeks.org/cpp/command-line-arguments-in-c-cpp/
int main (int argc, char *argv[]) {

    // If only giving a search term
    if (argc == 1) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    // If no file passed, grep for direct user input
    if (argc == 2) {
        read_and_print_file(stdin, argv[1]);
        return 0;
    }

    // If searched word/string is empty, do not print anything
    if (strcmp(argv[1],"") == 0) {
        exit(0);
    }

    // A for loop which calls read_and_print_file
    // for each argv file name

    for (int i = 2; i < argc; i++) {

        FILE *file = fopen(argv[i], "r");

        if (file == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }

        read_and_print_file(file, argv[1]);

        fclose(file);
    }

    return 0;
}