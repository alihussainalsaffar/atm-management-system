#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

#ifdef USE_SQLITE
#include <sqlite3.h>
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

const char *storageBackendName(void)
{
#ifdef USE_SQLITE
    return "SQLite";
#else
    return "Text Files";
#endif
}

#ifdef USE_SQLITE
static int sqliteExec(sqlite3 *db, const char *sql)
{
    char *errMsg = NULL;
    int rc = sqlite3_exec(db, sql, NULL, NULL, &errMsg);
    if (rc != SQLITE_OK)
    {
        if (errMsg)
        {
            sqlite3_free(errMsg);
        }
        return 0;
    }
    return 1;
}

static int ensureSqliteSchema(void)
{
    sqlite3 *db;

    if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
    {
        return 0;
    }

    if (!sqliteExec(db,
                    "CREATE TABLE IF NOT EXISTS users ("
                    "id INTEGER PRIMARY KEY,"
                    "username TEXT UNIQUE NOT NULL,"
                    "password TEXT NOT NULL"
                    ");"))
    {
        sqlite3_close(db);
        return 0;
    }

    if (!sqliteExec(db,
                    "CREATE TABLE IF NOT EXISTS accounts ("
                    "id INTEGER PRIMARY KEY,"
                    "user_id INTEGER NOT NULL,"
                    "username TEXT NOT NULL,"
                    "account_id INTEGER UNIQUE NOT NULL,"
                    "creation_month INTEGER NOT NULL,"
                    "creation_day INTEGER NOT NULL,"
                    "creation_year INTEGER NOT NULL,"
                    "country TEXT NOT NULL,"
                    "phone TEXT NOT NULL,"
                    "balance REAL NOT NULL,"
                    "account_type TEXT NOT NULL"
                    ");"))
    {
        sqlite3_close(db);
        return 0;
    }

    sqlite3_close(db);
    return 1;
}

static int getNextUserId(void)
{
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int nextId = 0;

    if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
    {
        return 0;
    }

    if (sqlite3_prepare_v2(db, "SELECT COALESCE(MAX(id), -1) + 1 FROM users;", -1, &stmt, NULL) != SQLITE_OK)
    {
        sqlite3_close(db);
        return 0;
    }

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        nextId = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return nextId;
}
#else
static int getNextUserId(void)
{
    FILE *file;
    int id;
    int maxId = -1;
    char name[64];
    char password[PASSWORD_HASH_LENGTH];

    file = fopen(USERS_FILE, "r");
    if (!file)
    {
        return 0;
    }

    while (fscanf(file, "%d %63s %71s", &id, name, password) == 3)
    {
        if (id > maxId)
        {
            maxId = id;
        }
    }

    fclose(file);
    return maxId + 1;
}
#endif

void ensureDataFiles(void)
{
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0777);
#endif

#ifdef USE_SQLITE
    if (!ensureSqliteSchema())
    {
        uiErrorf("System error: failed to initialize SQLite schema at '%s'.", DATABASE_FILE);
        exit(1);
    }
#else
    FILE *file;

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
#endif
}

#ifdef USE_SQLITE
static int updateStoredPassword(const char *username, const char *newPasswordHash)
{
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int ok = 0;

    if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
    {
        return 0;
    }

    if (sqlite3_prepare_v2(db, "UPDATE users SET password = ?1 WHERE username = ?2;", -1, &stmt, NULL) == SQLITE_OK)
    {
        sqlite3_bind_text(stmt, 1, newPasswordHash, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, username, -1, SQLITE_TRANSIENT);
        ok = (sqlite3_step(stmt) == SQLITE_DONE);
        sqlite3_finalize(stmt);
    }

    sqlite3_close(db);
    return ok;
}
#else
static int updateStoredPassword(const char *username, const char *newPasswordHash)
{
    FILE *in;
    FILE *out;
    int id;
    char name[64];
    char password[PASSWORD_HASH_LENGTH];
    int found = 0;

    in = fopen(USERS_FILE, "r");
    if (!in)
    {
        return 0;
    }

    out = fopen("data/users.txt.tmp", "w");
    if (!out)
    {
        fclose(in);
        return 0;
    }

    while (fscanf(in, "%d %63s %71s", &id, name, password) == 3)
    {
        if (strcmp(name, username) == 0)
        {
            strncpy(password, newPasswordHash, sizeof(password) - 1);
            password[sizeof(password) - 1] = '\0';
            found = 1;
        }
        fprintf(out, "%d %s %s\n", id, name, password);
    }

    fclose(in);
    fclose(out);

    if (!found)
    {
        remove("data/users.txt.tmp");
        return 0;
    }

    remove(USERS_FILE);
    if (rename("data/users.txt.tmp", USERS_FILE) != 0)
    {
        remove("data/users.txt.tmp");
        return 0;
    }

    return 1;
}
#endif

int findUserByName(const char *name, struct User *outUser)
{
#ifdef USE_SQLITE
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int found = 0;

    if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
    {
        return 0;
    }

    if (sqlite3_prepare_v2(db,
                           "SELECT id, username, password FROM users WHERE username = ?1 LIMIT 1;",
                           -1,
                           &stmt,
                           NULL) != SQLITE_OK)
    {
        sqlite3_close(db);
        return 0;
    }

    sqlite3_bind_text(stmt, 1, name, -1, SQLITE_TRANSIENT);
    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        found = 1;
        if (outUser)
        {
            const unsigned char *dbName = sqlite3_column_text(stmt, 1);
            const unsigned char *dbPassword = sqlite3_column_text(stmt, 2);

            outUser->id = sqlite3_column_int(stmt, 0);
            snprintf(outUser->name, sizeof(outUser->name), "%s", dbName ? (const char *)dbName : "");
            snprintf(outUser->password, sizeof(outUser->password), "%s", dbPassword ? (const char *)dbPassword : "");
        }
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return found;
#else
    FILE *file;
    struct User current;

    file = fopen(USERS_FILE, "r");
    if (!file)
    {
        return 0;
    }

    while (fscanf(file, "%d %63s %71s", &current.id, current.name, current.password) == 3)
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
#endif
}

int authenticateUser(const char *name, const char *password, struct User *outUser)
{
    struct User user;
    if (!findUserByName(name, &user))
    {
        return 0;
    }

    if (!verifyPassword(password, user.password))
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
    struct User user;
    char passwordHash[PASSWORD_HASH_LENGTH];

    user.id = getNextUserId();
    strncpy(user.name, name, sizeof(user.name) - 1);
    user.name[sizeof(user.name) - 1] = '\0';

    hashPasswordSha256(password, passwordHash);
    strncpy(user.password, passwordHash, sizeof(user.password) - 1);
    user.password[sizeof(user.password) - 1] = '\0';

#ifdef USE_SQLITE
    {
        sqlite3 *db;
        sqlite3_stmt *stmt;
        int ok = 0;

        if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
        {
            return 0;
        }

        if (sqlite3_prepare_v2(db,
                               "INSERT INTO users(id, username, password) VALUES(?1, ?2, ?3);",
                               -1,
                               &stmt,
                               NULL) == SQLITE_OK)
        {
            sqlite3_bind_int(stmt, 1, user.id);
            sqlite3_bind_text(stmt, 2, user.name, -1, SQLITE_TRANSIENT);
            sqlite3_bind_text(stmt, 3, user.password, -1, SQLITE_TRANSIENT);

            ok = (sqlite3_step(stmt) == SQLITE_DONE);
            sqlite3_finalize(stmt);
        }

        sqlite3_close(db);
        if (!ok)
        {
            return 0;
        }
    }
#else
    {
        FILE *file = fopen(USERS_FILE, "a");
        if (!file)
        {
            return 0;
        }

        fprintf(file, "%d %s %s\n", user.id, user.name, user.password);
        fclose(file);
    }
#endif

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

    uiSection("Login");
    readLine("Username: ", name, sizeof(name));
    readLine("Password: ", password, sizeof(password));

    if (!findUserByName(name, &foundUser))
    {
        uiErrorf("Invalid credentials: username '%s' does not exist.", name);
        return 0;
    }

    if (!verifyPassword(password, foundUser.password))
    {
        uiErrorf("Invalid credentials: incorrect password for user '%s'.", name);
        return 0;
    }

    if (!isPasswordHashFormat(foundUser.password))
    {
        char newHash[PASSWORD_HASH_LENGTH];
        hashPasswordSha256(password, newHash);
        if (updateStoredPassword(foundUser.name, newHash))
        {
            strncpy(foundUser.password, newHash, sizeof(foundUser.password) - 1);
            foundUser.password[sizeof(foundUser.password) - 1] = '\0';
            uiWarnf("Password for '%s' was migrated to encrypted storage.", foundUser.name);
        }
    }

    if (loggedUser)
    {
        *loggedUser = foundUser;
    }

    uiSuccessf("Login successful. Welcome, %s.", foundUser.name);
    return 1;
}

int registerMenu(void)
{
    char name[64];
    char password[64];
    char confirm[64];
    struct User user;
    char reason[128];

    uiSection("Register");
    readLine("New username (no spaces): ", name, sizeof(name));
    readLine("New password (no spaces): ", password, sizeof(password));
    readLine("Confirm password: ", confirm, sizeof(confirm));

    if (!isUsernameValid(name, reason, sizeof(reason)))
    {
        uiErrorf("Registration failed: %s", reason);
        return 0;
    }

    if (findUserByName(name, NULL))
    {
        uiErrorf("Registration failed: username '%s' is already taken.", name);
        return 0;
    }

    if (!isPasswordValid(password, reason, sizeof(reason)))
    {
        uiErrorf("Registration failed: %s", reason);
        return 0;
    }

    if (strcmp(password, confirm) != 0)
    {
        uiErrorf("Registration failed: password confirmation does not match.");
        return 0;
    }

    if (!registerUser(name, password, &user))
    {
#ifdef USE_SQLITE
        uiErrorf("Registration failed: unable to write user data to '%s'.", DATABASE_FILE);
#else
        uiErrorf("Registration failed: unable to write user data to '%s'.", USERS_FILE);
#endif
        return 0;
    }

    uiSuccessf("User '%s' registered successfully.", user.name);
    return 1;
}
