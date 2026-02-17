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

static int isUsernameValid(const char *name, char *reason, size_t reasonSize)
{
    size_t len;
    if (!name)
    {
        snprintf(reason, reasonSize, "username is missing.");
        return 0;
    }

    len = strlen(name);
    if (len == 0)
    {
        snprintf(reason, reasonSize, "username cannot be empty.");
        return 0;
    }
    if (containsWhitespace(name))
    {
        snprintf(reason, reasonSize, "username cannot contain spaces.");
        return 0;
    }
    if (len < 3)
    {
        snprintf(reason, reasonSize, "username must be at least 3 characters.");
        return 0;
    }
    if (len > 30)
    {
        snprintf(reason, reasonSize, "username must be 30 characters or less.");
        return 0;
    }

    return 1;
}

static int isPasswordValid(const char *password, char *reason, size_t reasonSize)
{
    size_t len;
    if (!password)
    {
        snprintf(reason, reasonSize, "password is missing.");
        return 0;
    }

    len = strlen(password);
    if (len == 0)
    {
        snprintf(reason, reasonSize, "password cannot be empty.");
        return 0;
    }
    if (containsWhitespace(password))
    {
        snprintf(reason, reasonSize, "password cannot contain spaces.");
        return 0;
    }
    if (len < 6)
    {
        snprintf(reason, reasonSize, "password must be at least 6 characters.");
        return 0;
    }
    if (len > 50)
    {
        snprintf(reason, reasonSize, "password must be 50 characters or less.");
        return 0;
    }

    return 1;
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
    struct User foundUser;

    readLine("Username: ", name, sizeof(name));
    readLine("Password: ", password, sizeof(password));

    if (!findUserByName(name, &foundUser))
    {
        printf("Invalid credentials: username '%s' does not exist.\n", name);
        return 0;
    }

    if (strcmp(foundUser.password, password) != 0)
    {
        printf("Invalid credentials: incorrect password for user '%s'.\n", name);
        return 0;
    }

    if (loggedUser)
    {
        *loggedUser = foundUser;
    }

    printf("Login successful. Welcome, %s.\n", foundUser.name);
    return 1;
}

int registerMenu(void)
{
    char name[64];
    char password[64];
    char confirm[64];
    struct User user;
    char reason[128];

    readLine("New username (no spaces): ", name, sizeof(name));
    readLine("New password (no spaces): ", password, sizeof(password));
    readLine("Confirm password: ", confirm, sizeof(confirm));

    if (!isUsernameValid(name, reason, sizeof(reason)))
    {
        printf("Registration failed: %s\n", reason);
        return 0;
    }

    if (findUserByName(name, NULL))
    {
        printf("Registration failed: username '%s' is already taken.\n", name);
        return 0;
    }

    if (!isPasswordValid(password, reason, sizeof(reason)))
    {
        printf("Registration failed: %s\n", reason);
        return 0;
    }

    if (strcmp(password, confirm) != 0)
    {
        printf("Registration failed: password confirmation does not match.\n");
        return 0;
    }

    if (!registerUser(name, password, &user))
    {
        printf("Registration failed: unable to write user data to '%s'.\n", USERS_FILE);
        return 0;
    }

    printf("User '%s' registered successfully.\n", user.name);
    return 1;
}
