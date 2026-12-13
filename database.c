#include "inverted_search.h"


void initialize_hash_table(Mainnode *hash_table[HASH_SIZE])
{
    for(int i = 0 ;  i < HASH_SIZE ; i++)
    {
        hash_table[i] = NULL;
    }
}

int hash_function (const char *word)
{
    if(isalpha((unsigned char)word[0]))
    {
        return tolower((unsigned char)word[0] - 'a'); 
    }
    return 26;
}


int insert_db (Mainnode *hash_table[HASH_SIZE], const char *word, const char *filename)
{
    int index = hash_function(word);
    
    // Step 1: Search for the word in the particular slot
    Mainnode *main_temp = hash_table[index];
    while(main_temp != NULL)
    {
        if(strcmp(main_temp->word, word) == 0)
        {
            break;
        }
        main_temp= main_temp->mainlink;
    }

    // Step 2 : Word not exist, create main node
    if(main_temp == NULL)
    {
        main_temp = malloc(sizeof(Mainnode));

        if(main_temp == NULL)
        {
            printf("Memory allocation failed\n");
            return 0;
        }

        strcpy(main_temp->word, word);
        main_temp->file_count = 0;
        main_temp->sublink = NULL;
        main_temp->mainlink = NULL;
        
        // Step 2(a): Insert the main node into the bucket
        if(hash_table[index] == NULL)
        {
            hash_table[index] = main_temp;
        }
        else{
            Mainnode *temp = hash_table[index];

            while(temp->mainlink != NULL)
            {
                temp = temp->mainlink;
            }
            temp->mainlink = main_temp;
        }
    }

    // Step 3: Search for fiename in the subnode
    Subnode *sub_temp = main_temp->sublink;

    while(sub_temp!= NULL)
    {
        if(strcmp(sub_temp->filename, filename) == 0)
        {
            sub_temp->word_count++;
            return 1;
        }
        sub_temp= sub_temp->link;
    }


    // Step 4: Filename not found, create subnode
    Subnode *new_sub = malloc(sizeof(Subnode));

    if(new_sub == NULL)
    {
        printf("Memory allocation failed\n");
        return 0;
    }

    strcpy(new_sub->filename, filename);
    new_sub->word_count = 1;
    new_sub->link = NULL;

    // Step 5: Attach main node and sub node
    if(main_temp->sublink == NULL)
    {
        main_temp->sublink = new_sub;
    }
    else
    {
        Subnode *temp = main_temp->sublink;
        while (temp->link != NULL)
        {
            temp = temp->link;
        }
        temp->link = new_sub;
    }
    main_temp->file_count++;
    return 1;
}


int create_db(Filenode *file_head, Mainnode *hash_table[HASH_SIZE])
{
    Filenode *file_temp = file_head;

    while( file_temp != NULL)
    {
        printf("INFO: Processing %s\n", file_temp->filename);
        FILE *fptr = fopen(file_temp->filename, "r");
        if(fptr == NULL)
        {
            printf("\033[31mERROR: Unable to open %s\033[0m\n", file_temp->filename);
            file_temp = file_temp->link;
            continue;
        }
        char word[100];

        while(fscanf(fptr, "%99s", word) == 1)
        {
            // convert the word to lowercase
            for(int i = 0 ; word[i] != '\0' ; i++)
            {
                word[i] = tolower((unsigned char)word[i]);
            }

            // Remove trailing punctuations
            // apple, apple!

            if(!insert_db(hash_table, word, file_temp->filename))
            {
                printf("\033[31mERROR: Failed to insert word %s\033[0m\n", word );
                fclose(fptr);
                return 0;
            }
        }
        fclose(fptr);
        file_temp = file_temp->link;
    }
    printf("\033[32mINFO: Database Creation Completed!\033[0m\n");
    return 1;    
}

void display_db(Mainnode *hash_table[HASH_SIZE])
{
    printf("\n=============================================================\n");
    printf("                       \033[34mDATABASE                              \033[0m\n");
    printf("=============================================================\n");
    printf("%-6s %-15s %-12s %-15s %-10s\n",
           "Index", "Word", "File Count", "Filename", "Count");
    printf("--------------------------------------------------------------\n");

    for(int i = 0; i < HASH_SIZE ; i++)
    {
        Mainnode *m_temp = hash_table[i];

        while(m_temp != NULL)
        {
            Subnode *s_temp = m_temp->sublink;
            int first = 1;

            while(s_temp != NULL)
            {
                if(first)
                    printf("%-6d %-15s %-12d %-15s %-10d\n",
                           i, m_temp->word, m_temp->file_count,
                           s_temp->filename, s_temp->word_count);
                else
                    printf("%-6s %-15s %-12s %-15s %-10d\n",
                           "", "", "", s_temp->filename, s_temp->word_count);

                first = 0;
                s_temp = s_temp->link;
            }

            printf("--------------------------------------------------------------\n");
            m_temp = m_temp->mainlink;
        }
    }
}


int search_db(Mainnode *hash_table[HASH_SIZE], const char *word)
{
    if(word == NULL || word[0] == '\0' || strlen(word) >= 100)
    {
        printf("Invalid Search Word\n");
        return 0;
    }

    //  Step 1: copy search word and convert into lowercase
    char search_word[100];
    strcpy(search_word, word);

    for(int i = 0; search_word[i] != '\0' ; i++)
    {
        search_word[i] = tolower((unsigned char)search_word[i]);
    }

    // Step 2: Calculate the index
    int index = hash_function(search_word);

    // Step 3: Search the corresponding slot
    Mainnode *m_temp = hash_table[index];

    while(m_temp != NULL)
    {
        if(strcmp(m_temp->word, search_word) == 0)
        {
            // Step 4: Display word information
            printf("\n\033[1;32mWord found in the database\033[0m\n");
            printf("-------------------------------------------------------------\n");
            printf("%-6s %-15s %-12s %-15s %-10s\n",
                   "Index", "Word", "File Count", "Filename", "Count");
            printf("-------------------------------------------------------------\n");

            Subnode *s_temp = m_temp->sublink;
            int first = 1;

            while(s_temp != NULL)
            {
                if(first)
                    printf("%-6d %-15s %-12d %-15s %-10d\n",
                           index, m_temp->word, m_temp->file_count,
                           s_temp->filename, s_temp->word_count);
                else
                    printf("%-6s %-15s %-12s %-15s %-10d\n",
                           "", "", "", s_temp->filename, s_temp->word_count);

                first = 0;
                s_temp = s_temp->link;
            }
            printf("-------------------------------------------------------------\n");

            return 1;          
        }
        m_temp = m_temp->mainlink;
    }
    printf("\n\033[1;31mWord %s is not found in the database.\033[0m\n", search_word);
    return 0;
}


int update_db(Mainnode *hash_table[HASH_SIZE], Filenode **head)
{
    char update_file[100];

    // Step 1: Read the filename from user
    printf("Enter the file name to update: ");
    if(fgets(update_file, sizeof(update_file), stdin) == NULL)
    {
        return 0;
    }
    update_file[strcspn(update_file, "\n")] = '\0';

    // Subnode filename holds only 50 characters
    if(strlen(update_file) >= 50)
    {
        printf("\033[31mERROR: File name is too long\033[0m\n");
        return 0;
    }

    // Step 2: Validate the .txt file
    if(!validate_file(update_file))
    {
        return 0;
    }

    // Step 3 & 4: Already in file list? print error and stop
    if(is_duplicate(*head, update_file))
    {
        printf("\033[31mERROR: Duplicate file found (%s)\033[0m\n", update_file);
        return 0;
    }

    // Step 5: Insert the new file's words into the existing database
    FILE *fptr = fopen(update_file, "r");

    if(fptr == NULL)
    {
        printf("\033[31mERROR: Unable to open %s\033[0m\n", update_file);
        return 0;
    }

    char word[100];

    while(fscanf(fptr, "%99s", word) == 1)
    {
        for(int i = 0 ; word[i] != '\0' ; i++)
        {
            word[i] = tolower((unsigned char)word[i]);
        }

        if(!insert_db(hash_table, word, update_file))
        {
            printf("\033[31mERROR: Failed to insert word %s\033[0m\n", word);
            fclose(fptr);
            return 0;
        }
    }
    fclose(fptr);

    // Step 6: Add the filename to file list
    if(!insert_at_last(head, update_file))
    {
        return 0;
    }

    printf("\033[32mDatabase updated with %s\033[0m\n", update_file);
    return 1;
}


int save_db(Mainnode *hash_table[HASH_SIZE], const char *filename)
{
    FILE *fptr = fopen(filename, "w");

    if(fptr == NULL)
    {
        printf("\033[31mERROR: Unable to create %s\033[0m\n", filename);
        return 0;
    }

    // Format: #hash_index;word;file_count;filename;word_count;filename;word_count...
    for(int i = 0; i < HASH_SIZE ; i++)
    {
        Mainnode *m_temp = hash_table[i];

        while(m_temp != NULL)
        {
            fprintf(fptr, "#%d;%s;%d", i, m_temp->word, m_temp->file_count);

            Subnode *s_temp = m_temp->sublink;
            while(s_temp != NULL)
            {
                fprintf(fptr, ";%s;%d", s_temp->filename, s_temp->word_count);
                s_temp = s_temp->link;
            }
            fprintf(fptr, "\n");
            m_temp = m_temp->mainlink;
        }
    }
    fclose(fptr);
    return 1;
}


