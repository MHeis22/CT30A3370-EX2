//
// Author: Manu Heiskanen
// Date: 19.11.2026
//

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

// Still at least missing a function which calls functions

// Need to split buffer (the input) to argv and argc.
// Source used for that: https://stackoverflow.com/questions/9210528/split-string-with-delimiters-in-c
// and https://c-for-dummies.com/blog/?p=1769
// need to also support characters such as &
int get_input(char* string, char* entries[]) {
    char** result = 0;
    size_t count = 0;
    char* entry = NULL;
    char* last_comma = 0;
    char* delim = " ";
    int i = 0;
    while ((entry = strsep(&string, delim)) != NULL) {
        entries[i] = entry;
        i++;
    }
    return i;
}


int prompt_and_read_input (FILE* file, char* entries[]) {
    char *buffer = NULL;
    size_t bufsize = 0;
    ssize_t chars;

    while (1) {
        printf("wish> ");
        chars = getline(&buffer, &bufsize, file); // buffer is the user input
        if (chars == -1) {
            free(buffer);
            return 0;
        }
        buffer[strcspn(buffer, "\n")] = '\0';

        // entries is an array of " " separated substrings of buffer
        // argc is the count of arguments
        int argc = get_input(buffer, entries);

        // if an argument is passed and it is exit, exit from wish
        if (argc!=0 && (strcmp(entries[0],"exit") == 0)) {
            free(buffer);
            exit (0);
        }
    }
}

int main() {
    char* entries[128];
    prompt_and_read_input(stdin, entries);
    return 0;
}