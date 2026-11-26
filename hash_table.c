#include "hash_table.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


//Initialising Hash Table
void initialise_hash_table(HashTable *ht)
{
    if (ht == NULL)
    {
        return;
    }

    //Going through all buckets to be set as NULL
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
    {
        ht->buckets[i] = NULL;
    }
}

// This function should return a valid hash table
// index (which will be a value >= 0), or a value 
// of -1 if an error or issue is detected.
// Don't use the ERROR return type, use -1 instead
int get_bucket_for_user(int user_id)
{
    if (user_id < 0)
    {
        return -1;
    }
    else
    {
        return user_id % HASH_TABLE_SIZE;
    }
}

// This function should return a pointer to a user found
// or a value of NULL otherwise. Don't use the ERROR return type
User *find_user(const HashTable *ht, int user_id)
{
    if (ht == NULL)
    {
        return NULL;
    }

    //get the bucket for this user
    int bucket = get_bucket_for_user(user_id);

    if (bucket == -1)
    {
        return NULL;
    }

    // pointing at the first user in bucket
    User *current = ht->buckets[bucket];

    while (current != NULL)
    {
        //looking for a matching user id
        if (current->user_id == user_id)
        {
            return current;
        }
        //moving to the other user
        current = current->next;
    }

    // Failed to find a matching user id
    return NULL;
}

// This function should return SUCCESS upon successful addition
// of user to table (or successful updating of existing user).
// It should return ERROR for any other outcome.
int register_user(HashTable *ht, int user_id, char password[])
{
    if (ht == NULL)
    {
        return ERROR;
    }

    if (password == NULL)
    {
        return ERROR;
    }

    if (user_id < 0)
    {
        return ERROR;
    }

    //ckecing if password too long
    if (strlen(password) > MAX_PASSWORD_LEN)
    {
        return ERROR;
    }

    // get the bucket for this user
    int bucket = get_bucket_for_user(user_id);

    if (bucket == -1)
    {
        return ERROR;
    }

    // checking if there is already an existing user.
    User *current = find_user(ht, user_id);

    //if there is really a user with that id, then update its password
    if (current != NULL)
    {
        strcpy(current->password, password);
        return SUCCESS;
    }

    //giving memeory space for new users
    User *new_user = malloc(sizeof(User));

    //checking if memory was allocated with success
    if (new_user == NULL)
    {
        return ERROR;
    }
    
    // Storing the user id and password
    new_user->user_id = user_id;
    strcpy(new_user->password, password);

    //Match existing bucket list to new users and make new user at top of bucket
    new_user->next = ht->buckets[bucket];
    ht->buckets[bucket] = new_user;

    return SUCCESS;
}

// This function should return SUCCESS if it ascertains that 
// the password provided is a correct match for the relevant
// user in the table (as identified by 'user_id').
// It should return ERROR for any other outcome.
int is_valid_password(const HashTable *ht, int user_id, char password[])
{

    if (ht == NULL)
    {
        return ERROR;
    }

    if (password == NULL)
    {
        return ERROR;
    }

    if (user_id < 0)
    {
        return ERROR;
    }

    // get the bucket for this user
    int bucket = get_bucket_for_user(user_id);

    if (bucket == -1)
    {
        return ERROR;
    }

    //finding user in hash table
    User *current = find_user(ht, user_id);

    // cheking if user is really in hash table
    if (current == NULL)
    {
        return ERROR;
    }

    // Check whether the entered password matches.
    if (strcmp(current->password, password) == 0)
    {
        return SUCCESS;
    }

    return ERROR;
}




void free_buckets(HashTable *ht)
{

    if (ht == NULL)
    {
        return;
    }

    // Iteratin through all buckets in the hash table.
    for (int i = 0; i < HASH_TABLE_SIZE; i++)
    {
        // Point to the first user in bucket.
        User *current = ht->buckets[i];

        // go through each user
        while (current != NULL)
        {
            //before freeing memory, saving the next user first
            User *next = current->next;

            // freeing the cureent user's memory
            free(current);

            //moving to th other user
            current = next;
        }

        // Mark the bucket as empty.
        ht->buckets[i] = NULL;
    }
}

// This function should return SUCCESS upon successful loading
// of data from the file. 
// It should return ERROR for any other outcome.
int load_users_from_file(HashTable *ht, char filename[])
{
    //declared variable
    FILE *file;
    int user_id;
    int result;
    char password[MAX_PASSWORD_LEN + 2];

    if (ht == NULL)
    {
        return ERROR;
    }

    if (filename == NULL)
    {
        return ERROR;
    }

    //file opened only for reading only
    file = fopen(filename, "r");

    if (file == NULL)
    {
        return ERROR;
    }

    //read user id and password from file
    while ((result = fscanf(file, "%d %41s", &user_id, password)) == 2)
    {
         if (user_id < 0)
        {
            fclose(file);
            free_buckets(ht);
            return ERROR;
        }

        //checking if password too long
        if (strlen(password) > MAX_PASSWORD_LEN)
        {
            fclose(file);
            free_buckets(ht);
            return ERROR;
        }

        //registering user in hash table
        if (register_user(ht, user_id, password) != SUCCESS)
        {
            fclose(file);
            free_buckets(ht);
            return ERROR;
        }
    }

    //looking for any invalid data in file
    if (result != EOF)
    {
        fclose(file);
        free_buckets(ht);
        return ERROR;
    }

    // Check for file read errors.
    if (ferror(file))
    {
        fclose(file);
        free_buckets(ht);
        return ERROR;
    }

    fclose(file);

    for (int i = 0; i < HASH_TABLE_SIZE; i++)
    {
        //intialising previous and current users
        User *previous = NULL;
        User *current = ht->buckets[i];

        while (current != NULL)
        {

            User *next = current->next;

            current->next = previous;
            previous = current;
            current = next;
        }

        ht->buckets[i] = previous;
    }

    return SUCCESS;
}