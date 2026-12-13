#include "inverted_search.h"

int validate_file(const char *filename)
{
    // Step 1: Validate file extension
    const char *extension = strrchr(filename , '.');

    if(extension == NULL || strcmp(extension, ".txt") != 0)
    {
        printf("\033[31mERROR: %s is not a .txt file\033[0m\n", filename);
        printf("\n");
        return 0;
    }

    // Step 2: File exist and can be opened?
    FILE *fptr = fopen(filename, "r");

        // File open validation
    if(fptr == NULL)
    {
        printf("\033[31mERROR: Unable to open %s file\033[0m\n", filename);
        printf("\n");
        return 0;
    }

    // Step 3: File empty or not?

    int ch = fgetc(fptr);
    
    if(ch == EOF)
    {
        printf("\033[31mERROR: %s file is not empty\033[0m\n", filename); printf("\n");
        fclose(fptr);
        return 0;
    }

    // Step 4: File passed all the validations so return 1
    fclose(fptr);
    return 1;
}
