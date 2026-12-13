#include "inverted_search.h"

int main(int argc, char *argv[])
{
    // Step 1 : No argument with filename 
    if(argc == 1)
    {
        printf("\n");
        printf("\033[31mError: Invalid arguments\033[0m\n"); 
        printf("+------------------------------------------------+\n");
        printf("|              *** Expected Usage ***            |\n");
        printf("|                                                |\n");
        printf("| ./a.out <filename1.txt> <filename2.txt> ...    |\n");
        printf("+------------------------------------------------+\n");
        return 1;
    }

    Filenode *head = NULL;
    Mainnode *hash_table[HASH_SIZE];
    initialize_hash_table(hash_table);

    int choice;
    int db_created = 0;          // 1 after Create Database is done
    char input[100];

    while(1)
    {
        printf("\n+------------------------------+\n");
        printf("|     \033[1;34mINVERTED SEARCH MENU\033[0m     |\n");
        printf("+------------------------------+\n");
        printf("| %-28s |\n", "1. Create Database");
        printf("| %-28s |\n", "2. Display Database");
        printf("| %-28s |\n", "3. Search Word");
        printf("| %-28s |\n", "4. Save Database");
        printf("| %-28s |\n", "5. Update Database");
        printf("| %-28s |\n", "6. Exit");
        printf("+------------------------------+\n");
        printf("Enter your choice: ");

        if(fgets(input, sizeof(input), stdin) == NULL || sscanf(input, "%d", &choice) != 1)
        {
            printf("\033[31mInvalid input! Enter a number from 1 to 6\033[0m\n");
            continue;
        }
        printf("---------------------------\n");

        switch(choice)
        {
            case 1:
                if(db_created)
                {
                    printf("\033[31mDatabase is already created!\033[0m\n");
                    break;
                }

                /* File validations */
                printf("\n --- FILE VALIDATION --- \n ");

                for (int i = 0; i <= 100; i += 2)
                {
                    printf("\r");
                    for (int j = 0; j < 50; j++)
                        printf(j < i / 2 ? "█" : " ");
                    printf(" %d%%", i);
                    fflush(stdout);
                    usleep(100000);
                }
                printf("\n"); printf("\n");

                // Argument with filename -- Create SLL --
                for(int i = 1 ; i< argc ; i++)
                {
                    if(validate_file(argv[i]))
                    {
                        // File valid, but duplicate?
                        if(is_duplicate(head, argv[i]))
                        {
                            printf("\033[31mERROR: Duplicate file found (%s)\033[0m\n", argv[i]);
                            printf("\n");
                            continue;
                        }
                        
                        // Insert into SLL
                        if(insert_at_last(&head ,argv[i]))
                        {
                            printf("INFO: %s file, Successfully inserted!\n", argv[i]);
                            printf("\n");
                        }
                    }
                }

                // Print valid file names and create database
                if(head != NULL)
                {
                    print_file_list(head);
                    if(create_db(head, hash_table))
                    {
                        db_created = 1;
                        printf("\n\033[1;33mDatabase Created Successfully!! \033[0m\n");
                    }
                }
                else
                {
                    printf("\033[31mNo valid Files are available!\033[0m\n");
                }
                break;

            case 2:
                if(!db_created)
                    printf("\033[31mCreate the database first (option 1)\033[0m\n");
                else
                    display_db(hash_table);
                break;

            case 3:
                if(!db_created)
                {
                    printf("\033[31mCreate the database first (option 1)\033[0m\n");
                }
                else
                {
                    char search_word[100];
                    printf("Enter the word to search: ");
                    if(fgets(search_word, sizeof(search_word), stdin) != NULL)
                    {
                        search_word[strcspn(search_word, "\n")] = '\0';
                        search_db(hash_table, search_word);
                    }
                }
                break;

            case 4:
                if(!db_created)
                {
                    printf("\033[31mCreate the database first (option 1)\033[0m\n");
                }
                else if(save_db(hash_table, "database.txt"))
                {
                    printf("\033[32mDatabase saved to database.txt\033[0m\n");
                }
                break;

            case 5:
                if(!db_created)
                    printf("\033[31mCreate the database first (option 1)\033[0m\n");
                else
                    update_db(hash_table, &head);
                break;

            case 6:
                // Save and exit the program
                printf("\n");
                if(db_created)
                {
                    if(save_db(hash_table, "database.txt"))
                        printf("\033[1;32mDatabase saved to database.txt\033[0m\n");
                }
                printf("Exiting...\n");
                return 0;

            default:
                printf("\033[1;31mInvalid choice! Enter a number from 1 to 6\033[0m\n");
        }
    }
}