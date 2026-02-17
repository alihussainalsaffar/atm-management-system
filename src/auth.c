#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#include "header.h"

static int containsWhitespace(const char *value)
{
    size_t i;
    for (i = 0; value[i] != '\0'; ++i)
    {
        if (isspace((unsigned char)value[i]))
        {
            return 1;
        }
    }
    return 0;
}

static int getNextUserId(void)
{
    FILE *file;
    int id;
    int maxId;
    char name[64];
    char password[64];

    maxId = -1;
    file = fopen(USERS_FILE, "r");
    if (!file)
    {
        return 0;
    }

    while (fscanf(file, "%d %63s %63s", &id, name, password) == 3)
    {
        if (id > maxId)
        {
            maxId = id;
        }
    }

    fclose(file);
    return maxId + 1;
}

void ensureDataFiles(void)
{
    FILE *file;

#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0777);
#endif

    file = fopen(USERS_FILE, "a");
    if (file)
    {
        fclose(file);
    }

    file = fopen(RECORDS_FILE, "a");
    if (file)
    {
        fclose(file);
    }
}

int findUserByName(const char *name, struct User *outUser)
{
    FILE *file;
    struct User current;

    file = fopen(USERS_FILE, "r");
    if (!file)
    {
        return 0;
    }

    while (fscanf(file, "%d %63s %63s", &current.id, current.name, current.password) == 3)
    {
        if (strcmp(current.name, name) == 0)
        {
            fclose(file);
            if (outUser)
            {
                *outUser = current;
            }
            return 1;
        }
    }

    fclose(file);
    return 0;
}

int authenticateUser(const char *name, const char *password, struct User *outUser)
{
    struct User user;
    if (!findUserByName(name, &user))
    {
        return 0;
    }
    if (strcmp(user.password, password) != 0)
    {
        return 0;
    }
    if (outUser)
    {
        *outUser = user;
    }
    return 1;
}

int registerUser(const char *name, const char *password, struct User *outUser)
{
    FILE *file;
    struct User user;

    if (strlen(name) == 0 || strlen(password) == 0)
    {
        return 0;
    }
    if (containsWhitespace(name) || containsWhitespace(password))
    {
        return 0;
    }
    if (findUserByName(name, NULL))
    {
        return 0;
    }

    user.id = getNextUserId();
    strncpy(user.name, name, sizeof(user.name) - 1);
    user.name[sizeof(user.name) - 1] = '\0';
    strncpy(user.password, password, sizeof(user.password) - 1);
    user.password[sizeof(user.password) - 1] = '\0';

    file = fopen(USERS_FILE, "a");
    if (!file)
    {
        return 0;
    }

    fprintf(file, "%d %s %s\n", user.id, user.name, user.password);
    fclose(file);

    if (outUser)
    {
        *outUser = user;
    }
    return 1;
}

int loginMenu(struct User *loggedUser)
{
    char name[64];
    char password[64];

    readLine("Username: ", name, sizeof(name));
    readLine("Password: ", password, sizeof(password));

    if (authenticateUser(name, password, loggedUser))
    {
        printf("Login successful.\n");
        return 1;
    }

    printf("Invalid username or password.\n");
    return 0;
}

int registerMenu(void)
{
    char name[64];
    char password[64];
    char confirm[64];
    struct User user;

    readLine("New username (no spaces): ", name, sizeof(name));
    readLine("New password (no spaces): ", password, sizeof(password));
    readLine("Confirm password: ", confirm, sizeof(confirm));

    if (strcmp(password, confirm) != 0)
    {
        printf("Passwords do not match.\n");
        return 0;
    }

    if (!registerUser(name, password, &user))
    {
        printf("Registration failed. Username might already exist or input is invalid.\n");
        return 0;
    }

    printf("User '%s' registered successfully.\n", user.name);
    return 1;
}
