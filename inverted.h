// Prevents the header file from being included multiple times.
#ifndef INVERTED_H
#define INVERTED_H

// Define ANSI escape codes to display coloured messages in the terminal.
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define YELLOW "\033[1;33m"
#define PURPLE "\033[1;35m"
#define CYAN "\033[1;36m"
#define WHITE "\033[1;37m"
#define RESET "\033[0m"

// Include standard library header files required for the project.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Define standard return values for successful and failed operations.
#define SUCCESS 1
#define FAILURE 0

/*
 * Structure Name : F_node
 * Description    : Stores input filenames in a singly linked list.
 */
typedef struct file
{
    char f_name[100];
    struct file *link;
} F_node;

/*
 * Structure Name : S_node
 * Description    : Stores filenames and the number of occurrences
 *                  of a word in each file.
 */
typedef struct Sub
{
    int word_count;
    char filename[100];
    struct Sub *sub_link;
} S_node;

/*
 * Structure Name : M_node
 * Description    : Stores each unique word, the number of files
 *                  containing it, and a link to its subnodes.
 */
typedef struct Main
{
    char word[50];
    int file_count;
    S_node *sub_link;
    struct Main *main_link;
} M_node;

/*
 * Structure Name : hash
 * Description    : Stores the hash index and the pointer to the
 *                  main linked list for that index.
 */
typedef struct Hashtable
{
    int index;
    M_node *H_link;
} hash;

// Function declarations used across different source files.
int create_database(hash *HT, F_node *head);
int add_word_to_data_base(char *word, char *filename, M_node **head);
void display_database(hash *HT);
void search_database(hash *HT);
void save_database(hash *HT);
int update_database(hash *HT, F_node **head);

void validate_files(int argc, char *argv[], F_node **head);
int insert_last(F_node **head, char *f_name);
int check_duplicates(F_node *head, char *f_name);
int print_filenames(F_node *head);
int get_index(char *word);
void hash_update(hash *HT);

#endif
