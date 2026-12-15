#include "inverted.h"

/*
1. Ask the user for the backup filename.
2. Open the backup file in write mode ("w").
3. Traverse all 27 hash-table entries.
4. For each non-empty index, write the index number.
5. Traverse its main nodes and write each word and file count.
6. Traverse its subnodes and write each filename and word count.
7. Close the backup file.
*/
void save_database(hash *HT)
{
    printf(PURPLE "\n========================================\n" RESET);
    printf(PURPLE "              SAVE DATABASE\n" RESET);
    printf(PURPLE "========================================\n" RESET);

    // Store the backup filename entered by the user.
    char back_file[100];

    printf(CYAN "\nEnter the backup file name: " RESET);
    scanf("%99s", back_file);

    // Open the backup file in write mode.
    FILE *fp = fopen(back_file, "w");

    // Check whether the backup file was created successfully.
    if (fp == NULL)
    {
        printf(RED "\n✗ Error: Unable to create backup file!\n" RESET);
        return;
    }

    // Traverse all 27 entries of the hash table.
    for (int i = 0; i < 27; i++)
    {
        // Process only hash entries containing words.
        if (HT[i].H_link != NULL)
        {
            // Write the hash index into the backup file.
            fprintf(fp, "#%d;", i);

            // Access the main linked list of the current hash index.
            M_node *temp = HT[i].H_link;

            while (temp != NULL)
            {
                // Write each unique word and its file count into the backup file.
                fprintf(fp, "%s;%d;", temp->word, temp->file_count);

                // Access the sub linked list of the current word.
                S_node *Sub = temp->sub_link;

                while (Sub != NULL)
                {
                    // Write the filename and word occurrence count into the backup file.
                    fprintf(fp, "%s;%d;", Sub->filename, Sub->word_count);

                    Sub = Sub->sub_link;
                }
                fprintf(fp, "#\n"); // mark after each word

                // Move to the next unique word.
                temp = temp->main_link;
            }
        }
    }
    fclose(fp);
    printf(GREEN "\n✓ DATABASE SAVED SUCCESSFULLY!\n" RESET);
    printf(CYAN "Backup file created successfully.\n" RESET);
    printf(WHITE "----------------------------------------\n" RESET);
}
