/* ls.c - A simple implementation of the 'ls' command in C
 *
 * This program lists the contents of a directory, similar to the Unix 'ls' command.
 * It supports various options such as displaying file details, sorting, and filtering.
 *
 * This is a fun and educational project to practice C programming and understand how file systems work.
 * 
 * This is human made.
 * 
 * Have fun going through the code and learning from it !


*/

#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/*
    * Function: parse_arguments
    * -------------------------
    * Parses command-line arguments and returns an array of options.
    *
    * argc: The number of command-line arguments.
    * argv: An array of strings representing the command-line arguments.
    *
    * returns: A pointer to an array of integers representing the parsed options.
    * 
    * Convention :
    *  * 0 - No option
    *  * 1 - Option -l (long listing format)
    *  * 2 - Option -a (include hidden files)
*/

#define OPTION_COUNT 3

int * parse_arguments(int argc, char *argv[]) {
    // Placeholder for argument parsing logic
    // This function will parse command-line arguments and return an array of options
    // return NULL; // Return NULL for now
    int *options = malloc(sizeof(int) * OPTION_COUNT);
    memset(options, 0, sizeof(int) * OPTION_COUNT);
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-l") == 0) {
            options[1] = 1; // Option -l
        } else if (strcmp(argv[i], "-a") == 0) {
            options[2] = 1; // Option -a
        } else {
            options[0] = 0; // No option
        }
    }
    return options;
}

int main(int argc, char *argv[]){
    int *options = parse_arguments(argc, argv);
    
    DIR *dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        free(options);
        return 1;
    }

    struct dirent *entry;
    while ((entry = readdir(dir)) != NULL) {
        if (options[2] == 1){
            if (options[1] == 1) {
                printf("\t %ld %s %ld %d %d\n", entry->d_ino, entry->d_name, entry->d_off, entry->d_reclen, entry->d_type); // For now, just print the name
            } else {
                printf("\t %s\n", entry->d_name);
            }
        } else if (options[2] == 0 && entry->d_name[0] != '.') {
            if (options[1] == 1) {
                printf("\t %ld %s %ld %d %d\n", entry->d_ino, entry->d_name, entry->d_off, entry->d_reclen, entry->d_type); // For now, just print the name
            } else {
                printf("\t %s\n", entry->d_name);
            }
        } 
    }

    free(options);
    closedir(dir);
    return 0;
}