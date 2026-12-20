//
// Author: Manu Heiskanen
// Date: 19.11.2026
//

#include <stdio.h>
#include <stdlib.h>

// Prints the contents of a file, unmodified.
int read_and_print_file (FILE* file) {
    char buffer[4096];

    while (fgets(buffer, sizeof(buffer), file) != NULL)
        printf("%s", buffer);

    return 0;
}

// Source used for command line arguments: https://www.geeksforgeeks.org/cpp/command-line-arguments-in-c-cpp/
int main (int argc, char *argv[]) {
    if (argc == 1) {
        return 0;
    }

    // A for loop which calls read_and_print_file
    // for each argv file name

    for (int i = 1; i < argc; i++) {

        FILE *file = fopen(argv[i], "r");

        if (file == NULL) {
            printf("my-cat: cannot open file\n");
            exit(1);
        }

        read_and_print_file(file);

        fclose(file);
    }

    return 0;
}