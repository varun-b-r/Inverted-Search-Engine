#include "inverted.h"

/*
We have three levels to traverse:

1. Hash table — indices from 0 to 26.
2. Main linked list — unique words.
3. Sub linked list — filenames and word counts.
*/
void display_database(hash *HT)
{
    printf(PURPLE "\n========================================\n" RESET);
    printf(PURPLE "           DATABASE CONTENTS\n" RESET);
    printf(PURPLE "========================================\n" RESET);

    // Traverse all 27 entries of the hash table.
    for (int i = 0; i < 27; i++)
    {
        // Process the hash entry only if it contains words.
        if (HT[i].H_link != NULL)
        {
            printf(CYAN "\n[Hash Index: %d]\n" RESET, HT[i].index);
            printf(WHITE "----------------------------------------\n" RESET);

            // Start traversing the main linked list of the current hash index.
            M_node *temp = HT[i].H_link;

            // Display each unique word and the number of files containing it.
            while (temp != NULL)
            {
                printf(CYAN "Word        : %s\n" RESET, temp->word);
                printf(WHITE "File Count  : %d\n" RESET, temp->file_count);

                printf(WHITE "----------------------------------------\n" RESET);

                // Access the sub linked list containing filenames and word counts.
                S_node *Sub = temp->sub_link;

                // Display filename and occurrence count for the current word.
                while (Sub != NULL)
                {
                    printf(GREEN "File        : %s\n" RESET, Sub->filename);
                    printf(GREEN "Occurrences : %d\n\n" RESET, Sub->word_count);
                    printf(WHITE "----------------------------------------\n" RESET);
                    Sub = Sub->sub_link;
                }

                // Move to the next unique word.
                temp = temp->main_link;
            }
        }
    }
}
