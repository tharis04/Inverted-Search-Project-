#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#define HASH_SIZE       27  // Total: a-z & non-alphabetic characters

// header file
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> // for sleep()
#include <ctype.h>


/* PHASE 1 - FILE VALIDATIONS */
typedef struct Filenode           // Store only the valid file using SLL
{
    char *filename;
    struct filenode *link;
} Filenode;


/* PHASE 2 - Create Database */
typedef struct Subnode            // stores the count of each word in each file
{
    char filename[50];
    int word_count;
    struct Subnode *link;
} Subnode;

typedef struct Mainnode            // stores each unique word
{
    char word[100];
    int file_count;
    struct Mainnode *mainlink;
    struct Subnode *sublink;
} Mainnode;

/* Function Declaration */ 

// File validation - PHASE 1
int validate_file(const char *filename);
int insert_at_last(Filenode **head, const char *filename);
int is_duplicate(Filenode *head, const char *filename);
void print_file_list(Filenode *head);

// Database Operations -  PHASE 2
void initialize_hash_table(Mainnode *hash_table[HASH_SIZE]);
int hash_function (const char *word);
int insert_db (Mainnode *hash_table[HASH_SIZE], const char *word, const char *filename);
int create_db(Filenode *file_head, Mainnode *hash_table[HASH_SIZE]);

// Display operations -  PHASE 3
void display_db(Mainnode *hash_table[HASH_SIZE]); 

// Search, Save, Update operations - PHASE 4
int search_db(Mainnode *hash_table[HASH_SIZE], const char *word);
int update_db(Mainnode *hash_table[HASH_SIZE], Filenode **head);
int save_db(Mainnode *hash_table[HASH_SIZE], const char *filename);



#endif