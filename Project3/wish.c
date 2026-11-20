//
// Author: Manu Heiskanen
// Date: 19.11.2026
//

#include <string.h>
#include <stdio.h>
#include <stdlib.h>



// Need to split buffer (the input) to argv and argc.
// Source used for that: https://stackoverflow.com/questions/9210528/split-string-with-delimiters-in-c
// need to also support characters such as &
char** get_input(char* a_str) {
    char** result = 0;
    size_t count = 0;
    char* tmp = a_str;
    char* last_comma = 0;
    char
}


int prompt_and_read_input (FILE* file) {
    char *buffer = NULL;
    size_t bufsize = 0;
    ssize_t chars;

    while (1) {
        printf("wish> ");
        chars = getline(&buffer, &bufsize, file);
        if (chars == -1) {
            free(buffer);
            return 0;
        }
    }
}

int main() {
    prompt_and_read_input(stdin);

    return 0;
}