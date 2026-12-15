#include "inverted.h"

/*
1. Initialize a temporary pointer with *head.
2. Traverse while temp != NULL.
3. Compare temp->word with the incoming word using strcmp().
4. If equal, we found the word.
5. Otherwise, move to temp->main_link.
*/
int add_word_to_data_base(char *word, char *filename, M_node **head)
{
    // Start traversing the main linked list.
    M_node *temp = *head;
    int found = 0;

    // Search for the word in the main linked list.
    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
        {
            found = 1;
            break;
        }
        temp = temp->main_link;
    }
    if (found == 1)
    {
        // Access the sub linked list of the matching word.
        S_node *Sub = temp->sub_link;
        while (Sub != NULL)
        {
            // Check whether the word already exists in the current filename.
            if (strcmp(Sub->filename, filename) == 0)
            {
                // Increment the occurrence count of the existing word.
                Sub->word_count++;
                break;
            }

            Sub = Sub->sub_link;
        }
        if (Sub == NULL)
        {
            // Same word + different filename
            // Allocate a new subnode when the word occurs in a different file.
            S_node *new = malloc(sizeof(S_node));

            if (new == NULL)
            {
                printf(RED "\n✗ Memory allocation failed for sub node!\n" RESET);
                return FAILURE;
            }

            // update the values
            new->word_count = 1; // Because we are creating this subnode after reading the word for the first time in this particular file.
            strcpy(new->filename, filename);
            new->sub_link = NULL;

            // Insert new subnode at the end
            S_node *last = temp->sub_link;

            while (last->sub_link != NULL)
            {
                last = last->sub_link;
            }

            // Link the new subnode at the end of the sub linked list.
            last->sub_link = new;

            // Increment the number of files containing this word.
            temp->file_count++;
        }
    }
    else
    {
        // Word does not exist
        // Create a new main node and its first subnode.
        // Allocate a new main node when the word is not present in the database.
        M_node *new_main = malloc(sizeof(M_node));

        if (new_main == NULL)
        {
            printf(RED "\n✗ Memory allocation failed for main node!\n" RESET);
            return FAILURE;
        }

        strcpy(new_main->word, word);
        new_main->file_count = 1;
        new_main->main_link = NULL;

        // Create the first subnode for the newly inserted word.
        S_node *new_sub = malloc(sizeof(S_node));

        if (new_sub == NULL)
        {
            printf(RED "\n✗ Memory allocation failed for sub node!\n" RESET);
            free(new_main);
            return FAILURE;
        }

        strcpy(new_sub->filename, filename);
        new_sub->word_count = 1;
        new_sub->sub_link = NULL;

        // Connect the first subnode to the main node.
        new_main->sub_link = new_sub;

        // Insert the new main node at the end of the main linked list.
        if (*head == NULL)
        {
            *head = new_main;
        }
        else
        {
            M_node *last = *head;

            while (last->main_link != NULL)
            {
                last = last->main_link;
            }
            last->main_link = new_main;
        }
    }
    return SUCCESS;
}
/*
1. Traverse the filename linked list.
2. Open each file in read mode.
3. Check whether the file opened successfully.
4. Read each word using fscanf().
5. Calculate its hash index using get_index().
6. Call add_word_to_data_base() to insert or update the word.
7. Close the file.
8. Move to the next filename.
9. Repeat until all files are processed.
*/
int create_database(hash *HT, F_node *head)
{
    printf(PURPLE "\n========================================\n" RESET);
    printf(PURPLE "             CREATE DATABASE\n" RESET);
    printf(PURPLE "========================================\n" RESET);

    int status = SUCCESS; // Track whether database creation is successful.
    int index;

    // Traverse the filename linked list and process each input file.
    while (head != NULL)
    {
        // Open the current input file in read mode.
        FILE *fp = fopen(head->f_name, "r");

        if (fp == NULL)
        {
            printf(RED "\n✗ Error: File opening failed!\n" RESET);
            head = head->link;
            continue;
        }

        char word[50];

        // Read each word from the file until the end of the file.
        while (fscanf(fp, "%49s", word) != EOF)
        {
            // Calculate the hash-table index using the first character of the word.
            index = get_index(word);

            // Insert the word into the appropriate hash-table linked list.
            if (add_word_to_data_base(word, head->f_name, &HT[index].H_link) == FAILURE)
            {
                status = FAILURE;
                break;
            }
        }

        fclose(fp);

        // Stop database creation if memory allocation fails.
        if (status == FAILURE)
        {
            printf(RED "\n✗ Database creation failed due to memory allocation error!\n" RESET);
            return FAILURE;
        }
        head = head->link;
    }
    printf(GREEN "\n✓ DATABASE CREATED SUCCESSFULLY!\n" RESET);
    printf(CYAN "All input files processed successfully.\n" RESET);
    printf(WHITE "----------------------------------------\n" RESET);
    return SUCCESS;
}
