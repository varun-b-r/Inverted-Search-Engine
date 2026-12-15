#include "inverted.h"

/*
1. Ask the user to enter a word.
2. Calculate its hash-table index using get_index().
3. Access the corresponding hash-table entry.
4. Traverse the main linked list and compare each word using strcmp().
5. If the word is found, traverse its subnodes and print filenames and word counts.
6. If the word is not found, print an appropriate message.
*/
void search_database(hash *HT)
{
    printf(PURPLE "\n========================================\n" RESET);
    printf(PURPLE "             SEARCH DATABASE\n" RESET);
    printf(PURPLE "========================================\n" RESET);
    char word[50]; // Store the word entered by the user.
    int found = 0; // Track whether the word is found in the database.

    printf(YELLOW "\nEnter the word to search: " RESET);
    scanf("%49s", word);

    // Calculate the hash index for the search word.
    int index = get_index(word);

    // Access the main linked list at the calculated index.
    M_node *temp = HT[index].H_link;

    // Traverse the main linked list to find the matching word.
    while (temp != NULL)
    {
        // Compare the stored word with the search word.
        if (strcmp(temp->word, word) == 0)
        {
            // Mark the word as found.
            found = 1;

            printf(GREEN "\n✓ WORD FOUND SUCCESSFULLY!\n" RESET);
            printf(CYAN "Word       : %s\n" RESET, temp->word);
            printf(CYAN "File Count : %d\n" RESET, temp->file_count);
            printf(WHITE "----------------------------------------\n" RESET);

            // Access the sub linked list of the matching word.
            S_node *Sub = temp->sub_link;

            // Display all filenames and occurrence counts associated with the word.
            while (Sub != NULL)
            {
                printf(GREEN "File        : %s\n" RESET, Sub->filename);
                printf(GREEN "Occurrences : %d\n\n" RESET, Sub->word_count);

                Sub = Sub->sub_link;
            }
        }

        // Move to the next main node.
        temp = temp->main_link;
    }

    // Display an error message if the word is not present in the database.
    if (found == 0)
    {
        printf(RED "\n✗ Error: Word not found in database!\n" RESET);
    }
}
