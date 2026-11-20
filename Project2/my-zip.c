// 8.10.2026
// Manu Heiskanen

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// How the program should work:

// 1. usage: .my-zpi file.txt > file.z (linux style output redirection)
// 2. Compression is mostly just for text, a 4-byte integer + a 1 byte ASCII character. So for example "aaaa" would be saved as "4a" or "0100a"
// 3. The integers must be written as binary numbers to the file and not ascii. Should be done with fwrite()


// Open file, character by character, compress each row into an array.
// write to file whenever no compression to do or a compressible list of characters changes to a different char
int read_and_get_reverse(FILE *filein, FILE *fileout) {
    char *line = NULL;
    size_t len = 0;
    char **array = NULL;
    int ccount = 0;
    int count = 0;

    int character;

    while ((character = fgetc(file)) != EOF) {
        fwrite(fileout,)
    }

    free(line);
    fclose(filein);
    fclose(fileout);
    return 1;
}