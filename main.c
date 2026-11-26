#include <stdio.h>
#include "hash_table.h"

int main()
{
    // Create and initialise the hash table
    HashTable ht;
    initialise_hash_table(&ht);

    // Test loading users from a file
    int result = load_users_from_file(&ht, "users.txt");

    if (result == SUCCESS)
    {
        printf("Test passed: Users loaded successfully.\n");
    }
    else
    {
        printf("Test failed: Could not load users.\n");
    }

    // Check whether user 123 was loaded
    User *user = find_user(&ht, 123);

    if (user != NULL)
    {
        printf("Test passed: User 123 was found.\n");
    }
    else
    {
        printf("Test failed: User 123 was not found.\n");
    }

    // Check the password for user 123
    if (is_valid_password(&ht, 123, "secret123") == SUCCESS)
    {
        printf("Test passed: Password is correct.\n");
    }
    else
    {
        printf("Test failed: Password is incorrect.\n");
    }

    // Free allocated memory
    free_buckets(&ht);

    return 0;
}