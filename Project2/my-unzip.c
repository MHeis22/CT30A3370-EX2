// 8.12.2026
// Konsta Saarilehto

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void readAndUnzipFile (int argc, char *argv[]) {
    int count;
    char ch;
    int fileCounter = 1;

    while (fileCounter < argc) {                                    //while loop continues until all given files have red
        FILE *file;
        file = fopen(argv[fileCounter], "r");
        if (file == NULL) {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[fileCounter]);
            exit(1);
        }

        while(fread(&count, sizeof(int), 1, file) == 1) {           //counts amount of same characters and stores it in count variable https://www.geeksforgeeks.org/c/fread-function-in-c/
            if (fread(&ch, sizeof(char), 1, file) == 1) {
                int i = 0;
                while (i < count) {                                 //prints saved characters "count" times
                    printf("%c", ch);
                    i++;
                }
            }                                                       //counter for files
        }
        fclose(file);
        fileCounter++;
    }
}

int main (int argc, char *argv[]) {
    if (argc < 2) {                                                 //if less than 2 command lines argument have given
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }
    readAndUnzipFile(argc, argv);
    return 0;
}