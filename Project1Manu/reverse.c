//
// Author: Manu Heiskanen
// Date: 15.10.2026
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tavoite:
// Luodaan ohjelma, joka 1. kääntää annetun merkkijonon (stdin->stdout)
// 2. Kääntää tiedoston ja tulostaa stdout
// 3. Kääntää tiedoston ja kirjoittaa sen toiseen tiedostoon

// Function to handle file writing
// this source was used to freshen up on file writing: https://www.w3schools.com/c/c_files_write.php
int write_file(char* output_name, char**lines_in_reverse, int* line_count) {
    FILE *file;
    
    file = fopen(output_name, "w");
    if (file == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", output_name);
        exit(1);
    }

    // Write rows to file from bottom
    for (int j = *line_count -1; j >= 0; j--) {
        fprintf(file,"%s", lines_in_reverse[j]);
        free(lines_in_reverse[j]);
    }
    free(lines_in_reverse);
    fclose(file);

    return 0;
}

// Function to handle reading file into array
// this source was used for the file reading part: https://www.zetcode.com/clang/getline/
char** read_and_get_reverse(FILE *file, int* line_count) {
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    char **array = NULL;
    int count = 0;

    // Read file into array until getline returns -1.
    while ((read = getline(&line, &len, file)) != -1) {
        array = realloc(array, (count + 1) * sizeof(char *)); // This still needs error handling

        array[count] = strdup(line);
        count++;
    }

    free(line);
    fclose(file);

    *line_count = count;
    return array;
}

int main(int argc, char *argv[]) {
    int line_count = 0;

    if (argc == 1) { // Only given the program call

        // Get the array and line number
        char **lines_in_reverse = read_and_get_reverse(stdin, &line_count);

        // Print the array row by row from the bottom
        for (int j = line_count -1; j >= 0; j--) {
            size_t len = strlen(lines_in_reverse[j]);
            
            if (len > 0 && lines_in_reverse[j][len - 1] == '\n') {
                fprintf(stdout,"%s", lines_in_reverse[j]);
            }

            else {
                fprintf(stdout,"%s\n", lines_in_reverse[j]);
            }

            free(lines_in_reverse[j]);
        }
        free(lines_in_reverse);
    }

    else if (argc == 2) { // Given a single file name
        FILE *file;
        file = fopen(argv[1], "r");
        if (file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }

        // Same as for argc==1

        char **lines_in_reverse = read_and_get_reverse(file, &line_count);

        for (int j = line_count -1; j >= 0; j--) {
            size_t len = strlen(lines_in_reverse[j]);

            if (len > 0 && lines_in_reverse[j][len - 1] == '\n') {
                fprintf(stdout,"%s", lines_in_reverse[j]);
            }

            else {
                fprintf(stdout,"%s\n", lines_in_reverse[j]);
            }

            free(lines_in_reverse[j]);
        }
        free(lines_in_reverse);
    }

    else if (argc == 3) { // Given two file names
        if (strcmp(argv[1],argv[2])==0) {
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }

        FILE *file;
        file = fopen(argv[1], "r");

        if (file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }

        // Again, get the array and updated line_count
        char **lines_in_reverse = read_and_get_reverse(file, &line_count);

        // Write the file
        write_file(argv[2], lines_in_reverse, &line_count);
    }

    else {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }
    return 0;
}