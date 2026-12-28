//
// Author: Manu Heiskanen, Konsta Saarilehto
// Date created: 19.11.2026
//

#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define ARRAY_LENGTH 128

int process(char* entries[]);

// Still at least missing a function which calls functions

// Fills the string input into the entries by splitting for any whitespace or tab.
// Source used for that: https://stackoverflow.com/questions/9210528/split-string-with-delimiters-in-c
// and https://c-for-dummies.com/blog/?p=1769
// need to also support characters such as &
int get_input(char* string, char* entries[]) {
    char* entry = NULL;
    char* delim = " \t";
    int i = 0;
    while ((entry = strsep(&string, delim)) != NULL) {
        if (*entry == '\0') {
            continue;
        }
        // Dont iterate over the length of the array (with NULL as last entry)
        if (i >= ARRAY_LENGTH -1) {
            break;
        }
        entries[i] = entry;
        i++;
    }

    // Last entry of entries is NULL
    entries[i] = NULL;
    return i;
}

//https://www.geeksforgeeks.org/c/making-linux-shell-c/
int handle_builtin(char* entries[], int argc) {
    // if an argument is passed and it is exit, exit from wish
    if (strcmp(entries[0], "exit") == 0) {
        // The commented out part is wrong based on instructions.
        // if (argc > 1) {
        //     char err[] = "An error has occurred\n";
        //     write(STDERR_FILENO, err, strlen(err));
        //     return 1;
        // }
        exit(0);
    }

    if (strcmp(entries[0], "cd") == 0) {
        if (argc != 2 || chdir(entries[1]) != 0) {
            char err[] = "An error has occurred\n";
            write(STDERR_FILENO, err, strlen(err));
        }
        return 1;
    }

    return 0;
}

int process(char* entries[]) {
    char path[256];
    snprintf(path, sizeof(path), "/bin/%s", entries[0]);                //this reads what command user has been written https://www.geeksforgeeks.org/c/snprintf-c-library/

    if (access(path, X_OK) != 0) {                                      //if user calls function that doesn't exist user get the error message
        char error_message[30] = "An error has occurred\n";
        write(STDERR_FILENO, error_message, strlen(error_message));
        return -1;
    }

    pid_t p = fork();                                                   //https://www.geeksforgeeks.org/c/fork-system-call/

    if (p < 0){                                                         //this checks if process creation failed and send the error message
        char error_message[30] = "An error has occurred\n";
        write(STDERR_FILENO, error_message, strlen(error_message));
        return -1;
    }

    else if (p == 0) {
        execv(path, entries);                                        //https://www.geeksforgeeks.org/c/exec-family-of-functions-in-c/
        exit(1);
    }

    else {
        waitpid(p, NULL, 0);                                        //wait for the child process finish
    }
    return 0;
}

// Prompts the user for a command and gets the users input and transfers it to be parsed.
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

        // entries is an array of words of the buffer which have been separated
        // by spaces or a tab
        // argc is the count of arguments
        int argc = get_input(buffer, entries);

        if (argc > 0) {
            if (!handle_builtin(entries, argc)) {
                process(entries);
            }
        }
    }

    return 0;
}


int main() {
    char* entries[ARRAY_LENGTH];
    prompt_and_read_input(stdin, entries);
    return 0;
}