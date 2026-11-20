// Author: Konsta Saarilehto
// Date: 20.11.2026

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define SIZE 100

int writeList(char wordsList[][SIZE]) {
    char word[SIZE];
    int wordCounter = 0;
    while (fgets(word, SIZE, stdin) != NULL) {      //reading the user input
        if (word[0] == '\n') {                      //if user write nothing while loop breaks   
            break;
        }
        strcpy(wordsList[wordCounter], word);       //copy the word that user writes to list

        wordCounter++;                              //add one to the word counter

    }
return wordCounter;
}

int readFile(char wordsList[][SIZE], char *fileName) {
    char word[SIZE];
    int wordCounter = 0;
    FILE *file;
    file = fopen(fileName, "r");
    if (file == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", fileName);
        exit(1);
    }
    while (fgets(word, SIZE, file) != NULL) {                   //read every line from file
        strcpy(wordsList[wordCounter], word);

        wordCounter++;
    }
    fclose(file);
    return wordCounter;
}

int writeFile(char wordsList[][SIZE],char *fileName, int wordCounter) {
    int i = 0;
    FILE *file;
    file = fopen(fileName, "w");
    for (i = wordCounter - 1; i >= 0; i--) {                    //by using word counter list every word that user wrote from last to first
            fprintf(file, "%s", wordsList[i]);                  //write every word in reverse order to file
        }
    fclose(file);
    return 0;
}

int main(int argc, char *argv[]) {
    char wordsList[SIZE][SIZE];
    int i = 0;

    if (argc == 1) {                                            //if no parameters
        int wordCounter = writeList(wordsList);                 //take the returned word count

        for (i = wordCounter - 1; i >= 0; i--) {                //by using word counter list every word that user wrote from last to first
            printf("%s", wordsList[i]);
        }
    }

    else if (argc == 2) {                                       //if one parameter
        int wordCounter = readFile(wordsList, argv[1]);

        for (i = wordCounter - 1; i >= 0; i--) {                //by using word counter list every word that user wrote from last to first
            printf("%s", wordsList[i]);
        }
    }

    else if (argc == 3) {                                       //if two parameter
        if (strcmp(argv[1], argv[2]) == 0) {                    //if input and output files are the same file
            fprintf(stderr, "Input and output file must differ\n");
            exit(1);
        }
        int wordCounter = readFile(wordsList, argv[1]);
        writeFile(wordsList, argv[2], wordCounter);
    }

    else if (argc > 3) {                                        //if three or more parameters
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }
return 0;
}