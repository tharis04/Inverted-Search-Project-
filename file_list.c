/* SLL operations */
#include "inverted_search.h"

// Duplicate file
int is_duplicate(Filenode *head, const char *filename)
{
    Filenode *temp = head;

    while(temp != NULL)
    {
        if(strcmp(temp->filename, filename) == 0)
        {
            return 1;
        }
        temp = temp->link;
    }
    return 0;
}

// SLL - Insert at last 
int insert_at_last(Filenode **head, const char *filename)
{
    
    // Step 1: Create a newnode and check memory allocation
    Filenode *newnode = malloc(sizeof(Filenode));
    
    if(newnode == NULL )
    {
        printf("Memory allocation failed\n");
        return 0;
    }

    // Step 2: Memory allocation for filename  
    newnode->filename = malloc(strlen(filename) + 1);

    if(newnode->filename == NULL)
    {
        printf("Memory allocation of file is failed\n");
        free(newnode);
        return 0;
    }

    // Step 3: Copy the filename
    strcpy(newnode->filename, filename);

    // Step 4: Initialize link member 
    newnode->link = NULL;
    
    // Step 5: Insert at last operation
    if(*head == NULL )
    {
        *head = newnode;
        return 1;
    }
    else
    {
        Filenode *temp = *head;
        
        while(temp->link != NULL )
        {
            temp = temp->link;
        }
        
        temp->link = newnode;
        return 1;
    }
}

void print_file_list(Filenode *head)
{
    Filenode *temp = head;

    printf("\n+----------------------------+\n");
    printf("|       Valid File List      |\n");
    printf("+----------------------------+\n");
    
    while(temp != NULL)
    {
        printf("| %-26.26s |\n", temp->filename);
        temp = temp->link;
    }

    printf("+----------------------------+\n");
}

