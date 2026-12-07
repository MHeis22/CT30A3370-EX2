// 7.12.2026
// Konsta Saarilehto

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void readAndZipFile (int argc, char *argv[]) {
    char temp = 0;
    int ch;
    int counter = 0;
    int fileCounter = 1;

    while (fileCounter < argc) {                                    //while loop continues until all given files have red
        FILE *file;
        file = fopen(argv[fileCounter], "r");
        if (file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[fileCounter]);
            exit(1);
        }

        while((ch = getc(file)) != EOF) {                           //https://www.tutorialspoint.com/c_standard_library/c_function_getc.htm
            if (counter == 0) {
                temp = ch;
                counter = 1;                                         //counter for characters
            }

            else if ((char)ch == temp) {
                counter++;
            }

            else {
                fwrite(&counter, sizeof(int), 1, stdout);           //prints result out in 4-byte form
                fwrite(&temp, sizeof(char), 1, stdout);
                counter = 1;
                temp = ch;
            }
        }
        fclose(file);
        fileCounter++;                                              //counter for files
    }

    if (counter > 0) {
        fwrite(&counter, sizeof(int), 1, stdout);                   //prints result out in 4-byte form
        fwrite(&temp, sizeof(char), 1, stdout);
    }

}

int main (int argc, char *argv[]) {
    if (argc < 2) {                                                 //if less than 2 command lines argument have given
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }
    readAndZipFile(argc, argv);
    return 0;
}