# Project 2. Unix Utilities
Manu Heiskanen and Konsta Saarilehto

my-cat.c - Manu Heiskanen
The basic idea of my-cat is to print a file to the terminal. The usage is ./my-cat [filename/s]. The program is very simple, it just checks that the user input is okay and then prints out each file in the line to the terminal. Filenames must have a space in between.

A check is done that there is at least one argument after the program call. There should be no memory-leaks or weird issues for long files.

my-grep.c - Manu Heiskanen
My-grep is a very similar program to my-cat, as it uses some of the same code blocks. Instead of it just printing everything, it checks if a searched word is in a line, line-by-line. If the word is in that line, it prints it entirely. Again, multiple filenames are supported in one command if they are separated by a whitespace.

There should be no memory-leaks or issues for long files.

my-zip.c - Konsta Saarilehto


my-unzip.c - Konsta Saarilehto
