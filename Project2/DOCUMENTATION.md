# Project 2. Unix Utilities
Manu Heiskanen and Konsta Saarilehto

my-cat.c - Manu Heiskanen
The basic idea of my-cat is to print a file to the terminal. The usage is ./my-cat [filename/s]. The program is very simple, it just checks that the user input is okay and then prints out each file in the line to the terminal. Filenames must have a space in between.

A check is done that there is at least one argument after the program call. There should be no memory-leaks or weird issues for long files.

my-grep.c - Manu Heiskanen
My-grep is a very similar program to my-cat, as it uses some of the same code blocks. Instead of it just printing everything, it checks if a searched word is in a line, line-by-line. If the word is in that line, it prints it entirely. Again, multiple filenames are supported in one command if they are separated by a whitespace.

There should be no memory-leaks or issues for long files.

my-zip.c - Konsta Saarilehto
The main goal was to create program that compresses text file (aaaabbbb) into binary format using run-length encoding, where each sequence of identical characters is stored as a 4-byte integer followed by a 1-byte character.The program has two functions readAndZipFile and main. readAndZipFile function while loop works until every file has been read. Function counts characters amount by using counter variable and when the character changes the counter becomes zero and counting starts over and the character before is printed to the terminal. The printing is implemented by using fwrite which prints results as a 4-byte form.

The main function checks that more than one command-line arguments are given and if not the program prints hint and closes the program.


my-unzip.c - Konsta Saarilehto
The my-unzip is very simple and it has reversed function than my-zip program. The program has two functions readAndUnzipFile and main. The readAndUnzipFile uses while loop same way as my-zip program readAndZipFile function. Then it reads the character count and the character from the file using fread and prints each character the specified number of times. 

The main function checks that more than one command-line arguments are given and if not the program prints hint and closes the program.