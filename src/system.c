#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef USE_SQLITE
#include <sqlite3.h>
#endif

#include "header.h"

static void normalizeAccountType(char *accountType)
{
    size_t i;
    for (i = 0; accountType[i] != '\0'; ++i)
    {
        accountType[i] = (char)tolower((unsigned char)accountType[i]);
    }

    if (strcmp(accountType, "saving") == 0)
    {
        strcpy(accountType, "savings");
    }
}

static int containsWhitespaceToken(const char *text)
{
    size_t i;
    for (i = 0; text[i] != '\0'; ++i)
    {
        if (isspace((unsigned char)text[i]))
        {
            return 1;
        }
    }
    return 0;
}

static int isValidCountryInput(const char *country, char *reason, size_t reasonSize)
{
    size_t i;
    size_t len = strlen(country);

    if (len == 0)
    {
        snprintf(reason, reasonSize, "country cannot be empty.");
        return 0;
    }
    if (containsWhitespaceToken(country))
    {
        snprintf(reason, reasonSize, "country must be a single word (no spaces).");
        return 0;
    }
    if (len > 30)
    {
        snprintf(reason, reasonSize, "country must be 30 characters or less.");
        return 0;
    }

    for (i = 0; i < len; ++i)
    {
        if (!isalpha((unsigned char)country[i]) && country[i] != '-')
        {
            snprintf(reason, reasonSize, "country can use letters and '-' only.");
            return 0;
        }
    }

    return 1;
}

static int isValidPhoneInput(const char *phone, char *reason, size_t reasonSize)
{
    size_t i;
    size_t len = strlen(phone);

    if (len == 0)
    {
        snprintf(reason, reasonSize, "phone number cannot be empty.");
        return 0;
    }
    if (len < 7 || len > 15)
    {
        snprintf(reason, reasonSize, "phone number must be between 7 and 15 digits.");
        return 0;
    }

    for (i = 0; i < len; ++i)
    {
        if (!isdigit((unsigned char)phone[i]))
        {
            snprintf(reason, reasonSize, "phone number must contain digits only.");
            return 0;
        }
    }

    return 1;
}

void trimNewline(char *text)
{
    size_t len = strlen(text);
    if (len > 0 && text[len - 1] == '\n')
    {
        text[len - 1] = '\0';
    }
}

void readLine(const char *prompt, char *buffer, size_t size)
{
    while (1)
    {
        printf("%s", prompt);
        if (!fgets(buffer, (int)size, stdin))
        {
            buffer[0] = '\0';
            return;
        }

        trimNewline(buffer);
        if (strlen(buffer) == 0)
        {
            uiWarnf("Input cannot be empty.");
            continue;
        }
        return;
    }
}

int readInt(const char *prompt, int min, int max)
{
    char line[128];
    char *end;
    long value;

    while (1)
    {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        if (*end != '\0')
        {
            uiWarnf("Please enter a valid integer.");
            continue;
        }
        if (value < min || value > max)
        {
            uiWarnf("Please enter a value between %d and %d.", min, max);
            continue;
        }
        return (int)value;
    }
}

double readDouble(const char *prompt, double minValue)
{
    char line[128];
    char *end;
    double value;

    while (1)
    {
        readLine(prompt, line, sizeof(line));
        value = strtod(line, &end);
        if (*end != '\0')
        {
            uiWarnf("Please enter a valid number.");
            continue;
        }
        if (value < minValue)
        {
            uiWarnf("Please enter a value greater than or equal to %.2f.", minValue);
            continue;
        }
        return value;
    }
}

static int isLeapYear(int year)
{
    return ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0));
}

static int daysInMonth(int month, int year)
{
    static const int days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month < 1 || month > 12)
    {
        return 0;
    }
    if (month == 2 && isLeapYear(year))
    {
        return 29;
    }
    return days[month - 1];
}

int parseDate(const char *value, struct Date *date)
{
    int month;
    int day;
    int year;

    if (sscanf(value, "%d/%d/%d", &month, &day, &year) != 3)
    {
        return 0;
    }
    if (year < 1900 || year > 3000)
    {
        return 0;
    }
    if (day < 1 || day > daysInMonth(month, year))
    {
        return 0;
    }

    date->month = month;
    date->day = day;
    date->year = year;
    return 1;
}

void formatDate(const struct Date *date, char *buffer, size_t size)
{
    snprintf(buffer, size, "%02d/%02d/%04d", date->month, date->day, date->year);
}

void addYears(const struct Date *input, int years, struct Date *output)
{
    *output = *input;
    output->year += years;
    if (output->month == 2 && output->day == 29 && !isLeapYear(output->year))
    {
        output->day = 28;
    }
}

int isValidAccountType(const char *accountType)
{
    return strcmp(accountType, "savings") == 0 ||
           strcmp(accountType, "current") == 0 ||
           strcmp(accountType, "fixed01") == 0 ||
           strcmp(accountType, "fixed02") == 0 ||
           strcmp(accountType, "fixed03") == 0;
}

int isFixedAccountType(const char *accountType)
{
    return strcmp(accountType, "fixed01") == 0 ||
           strcmp(accountType, "fixed02") == 0 ||
           strcmp(accountType, "fixed03") == 0;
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

static void copySqlText(char *dest, size_t size, const unsigned char *src)
{
    snprintf(dest, size, "%s", src ? (const char *)src : "");
}
#endif

int loadRecords(struct Record **records, size_t *count)
{
    *records = NULL;
    *count = 0;

#ifdef USE_SQLITE
    {
        sqlite3 *db;
        sqlite3_stmt *stmt;
        struct Record *items = NULL;
        size_t size = 0;
        size_t capacity = 0;

        if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
        {
            return 0;
        }

        if (sqlite3_prepare_v2(db,
                               "SELECT id, user_id, username, account_id, creation_month, creation_day, creation_year, country, phone, balance, account_type FROM accounts ORDER BY id;",
                               -1,
                               &stmt,
                               NULL) != SQLITE_OK)
        {
            sqlite3_close(db);
            return 0;
        }

        while (sqlite3_step(stmt) == SQLITE_ROW)
        {
            struct Record record;

            if (size == capacity)
            {
                struct Record *tmp;
                capacity = (capacity == 0) ? 16 : capacity * 2;
                tmp = (struct Record *)realloc(items, capacity * sizeof(*items));
                if (!tmp)
                {
                    free(items);
                    sqlite3_finalize(stmt);
                    sqlite3_close(db);
                    return 0;
                }
                items = tmp;
            }

            record.id = sqlite3_column_int(stmt, 0);
            record.userId = sqlite3_column_int(stmt, 1);
            copySqlText(record.username, sizeof(record.username), sqlite3_column_text(stmt, 2));
            record.accountId = sqlite3_column_int(stmt, 3);
            record.creationDate.month = sqlite3_column_int(stmt, 4);
            record.creationDate.day = sqlite3_column_int(stmt, 5);
            record.creationDate.year = sqlite3_column_int(stmt, 6);
            copySqlText(record.country, sizeof(record.country), sqlite3_column_text(stmt, 7));
            copySqlText(record.phone, sizeof(record.phone), sqlite3_column_text(stmt, 8));
            record.balance = sqlite3_column_double(stmt, 9);
            copySqlText(record.accountType, sizeof(record.accountType), sqlite3_column_text(stmt, 10));
            normalizeAccountType(record.accountType);

            items[size++] = record;
        }

        sqlite3_finalize(stmt);
        sqlite3_close(db);

        *records = items;
        *count = size;
        return 1;
    }
#else
    {
        FILE *file;
        struct Record *items;
        size_t size;
        size_t capacity;

        file = fopen(RECORDS_FILE, "r");
        if (!file)
        {
            return 1;
        }

        items = NULL;
        size = 0;
        capacity = 0;

        while (1)
        {
            struct Record record;
            int matched = fscanf(
                file,
                "%d %d %63s %d %d/%d/%d %63s %31s %lf %15s",
                &record.id,
                &record.userId,
                record.username,
                &record.accountId,
                &record.creationDate.month,
                &record.creationDate.day,
                &record.creationDate.year,
                record.country,
                record.phone,
                &record.balance,
                record.accountType);

            if (matched == EOF)
            {
                break;
            }

            if (matched != 11)
            {
                char discard[512];
                if (!fgets(discard, sizeof(discard), file))
                {
                    break;
                }
                continue;
            }

            normalizeAccountType(record.accountType);

            if (size == capacity)
            {
                struct Record *tmp;
                capacity = (capacity == 0) ? 16 : capacity * 2;
                tmp = (struct Record *)realloc(items, capacity * sizeof(*items));
                if (!tmp)
                {
                    free(items);
                    fclose(file);
                    return 0;
                }
                items = tmp;
            }

            items[size++] = record;
        }

        fclose(file);
        *records = items;
        *count = size;
        return 1;
    }
#endif
}

int saveRecords(const struct Record *records, size_t count)
{
#ifdef USE_SQLITE
    sqlite3 *db;
    sqlite3_stmt *stmt = NULL;
    size_t i;
    int ok = 1;

    if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
    {
        return 0;
    }

    if (!sqliteExec(db, "BEGIN IMMEDIATE;"))
    {
        sqlite3_close(db);
        return 0;
    }

    if (!sqliteExec(db, "DELETE FROM accounts;"))
    {
        sqliteExec(db, "ROLLBACK;");
        sqlite3_close(db);
        return 0;
    }

    if (sqlite3_prepare_v2(db,
                           "INSERT INTO accounts(id, user_id, username, account_id, creation_month, creation_day, creation_year, country, phone, balance, account_type) VALUES(?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11);",
                           -1,
                           &stmt,
                           NULL) != SQLITE_OK)
    {
        sqliteExec(db, "ROLLBACK;");
        sqlite3_close(db);
        return 0;
    }

    for (i = 0; i < count; ++i)
    {
        sqlite3_bind_int(stmt, 1, records[i].id);
        sqlite3_bind_int(stmt, 2, records[i].userId);
        sqlite3_bind_text(stmt, 3, records[i].username, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 4, records[i].accountId);
        sqlite3_bind_int(stmt, 5, records[i].creationDate.month);
        sqlite3_bind_int(stmt, 6, records[i].creationDate.day);
        sqlite3_bind_int(stmt, 7, records[i].creationDate.year);
        sqlite3_bind_text(stmt, 8, records[i].country, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 9, records[i].phone, -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 10, records[i].balance);
        sqlite3_bind_text(stmt, 11, records[i].accountType, -1, SQLITE_TRANSIENT);

        if (sqlite3_step(stmt) != SQLITE_DONE)
        {
            ok = 0;
            break;
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
    }

    sqlite3_finalize(stmt);

    if (ok)
    {
        ok = sqliteExec(db, "COMMIT;");
    }
    else
    {
        sqliteExec(db, "ROLLBACK;");
    }

    sqlite3_close(db);
    return ok;
#else
    FILE *file;
    size_t i;
    const char *tmpPath = "data/records.txt.tmp";

    file = fopen(tmpPath, "w");
    if (!file)
    {
        return 0;
    }

    for (i = 0; i < count; ++i)
    {
        fprintf(file, "%d %d %s %d %02d/%02d/%04d %s %s %.2f %s\n",
                records[i].id,
                records[i].userId,
                records[i].username,
                records[i].accountId,
                records[i].creationDate.month,
                records[i].creationDate.day,
                records[i].creationDate.year,
                records[i].country,
                records[i].phone,
                records[i].balance,
                records[i].accountType);
    }

    fclose(file);
    remove(RECORDS_FILE);
    if (rename(tmpPath, RECORDS_FILE) != 0)
    {
        remove(tmpPath);
        return 0;
    }
    return 1;
#endif
}

int appendRecord(const struct Record *record)
{
#ifdef USE_SQLITE
    sqlite3 *db;
    sqlite3_stmt *stmt;
    int ok = 0;

    if (sqlite3_open(DATABASE_FILE, &db) != SQLITE_OK)
    {
        return 0;
    }

    if (sqlite3_prepare_v2(db,
                           "INSERT INTO accounts(id, user_id, username, account_id, creation_month, creation_day, creation_year, country, phone, balance, account_type) VALUES(?1, ?2, ?3, ?4, ?5, ?6, ?7, ?8, ?9, ?10, ?11);",
                           -1,
                           &stmt,
                           NULL) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, record->id);
        sqlite3_bind_int(stmt, 2, record->userId);
        sqlite3_bind_text(stmt, 3, record->username, -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 4, record->accountId);
        sqlite3_bind_int(stmt, 5, record->creationDate.month);
        sqlite3_bind_int(stmt, 6, record->creationDate.day);
        sqlite3_bind_int(stmt, 7, record->creationDate.year);
        sqlite3_bind_text(stmt, 8, record->country, -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 9, record->phone, -1, SQLITE_TRANSIENT);
        sqlite3_bind_double(stmt, 10, record->balance);
        sqlite3_bind_text(stmt, 11, record->accountType, -1, SQLITE_TRANSIENT);

        ok = (sqlite3_step(stmt) == SQLITE_DONE);
        sqlite3_finalize(stmt);
    }

    sqlite3_close(db);
    return ok;
#else
    FILE *file = fopen(RECORDS_FILE, "a");
    if (!file)
    {
        return 0;
    }

    fprintf(file, "%d %d %s %d %02d/%02d/%04d %s %s %.2f %s\n",
            record->id,
            record->userId,
            record->username,
            record->accountId,
            record->creationDate.month,
            record->creationDate.day,
            record->creationDate.year,
            record->country,
            record->phone,
            record->balance,
            record->accountType);

    fclose(file);
    return 1;
#endif
}

int getNextRecordId(const struct Record *records, size_t count)
{
    size_t i;
    int maxId = -1;

    for (i = 0; i < count; ++i)
    {
        if (records[i].id > maxId)
        {
            maxId = records[i].id;
        }
    }
    return maxId + 1;
}

int findRecordIndexByAccountId(const struct Record *records, size_t count, int accountId)
{
    size_t i;
    for (i = 0; i < count; ++i)
    {
        if (records[i].accountId == accountId)
        {
            return (int)i;
        }
    }
    return -1;
}

static int resolveOwnedAccountIndex(const struct Record *records, size_t count, int accountId, int currentUserId, int *indexOut)
{
    int index = findRecordIndexByAccountId(records, count, accountId);
    if (index < 0)
    {
        return 0;
    }
    if (records[index].userId != currentUserId)
    {
        return -1;
    }

    if (indexOut)
    {
        *indexOut = index;
    }
    return 1;
}

void createNewAcc(struct User user)
{
    struct Record *records;
    size_t count;
    struct Record record;
    char dateInput[64];
    char type[16];
    char reason[128];

    uiSection("Create Account");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    record.accountId = readInt("Enter account ID: ", 1, 2147483647);
    if (findRecordIndexByAccountId(records, count, record.accountId) >= 0)
    {
        uiErrorf("Validation error: account ID %d already exists. Please choose a unique account ID.", record.accountId);
        free(records);
        return;
    }

    while (1)
    {
        readLine("Enter creation date (mm/dd/yyyy): ", dateInput, sizeof(dateInput));
        if (parseDate(dateInput, &record.creationDate))
        {
            break;
        }
        uiErrorf("Validation error: invalid date '%s'. Use a real date in mm/dd/yyyy format.", dateInput);
    }

    while (1)
    {
        readLine("Enter country (single word): ", record.country, sizeof(record.country));
        if (isValidCountryInput(record.country, reason, sizeof(reason)))
        {
            break;
        }
        uiErrorf("Validation error: %s", reason);
    }

    while (1)
    {
        readLine("Enter phone number: ", record.phone, sizeof(record.phone));
        if (isValidPhoneInput(record.phone, reason, sizeof(reason)))
        {
            break;
        }
        uiErrorf("Validation error: %s", reason);
    }

    record.balance = readDouble("Enter initial deposit amount: ", 0.0);

    while (1)
    {
        readLine("Enter account type (savings/current/fixed01/fixed02/fixed03): ", type, sizeof(type));
        normalizeAccountType(type);
        if (isValidAccountType(type))
        {
            strcpy(record.accountType, type);
            break;
        }
        uiErrorf("Validation error: '%s' is not a valid account type.", type);
    }

    record.id = getNextRecordId(records, count);
    record.userId = user.id;
    strncpy(record.username, user.name, sizeof(record.username) - 1);
    record.username[sizeof(record.username) - 1] = '\0';

    if (!appendRecord(&record))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: failed to write new account to '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: failed to write new account to '%s'.", RECORDS_FILE);
#endif
        free(records);
        return;
    }

    uiSuccessf("Account %d created successfully.", record.accountId);
    free(records);
}

void updateAccountInformation(struct User user)
{
    struct Record *records;
    size_t count;
    int accountId;
    int index;
    int field;
    int ownershipStatus;
    char reason[128];

    uiSection("Update Account Information");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    accountId = readInt("Enter account ID to update: ", 1, 2147483647);
    ownershipStatus = resolveOwnedAccountIndex(records, count, accountId, user.id, &index);
    if (ownershipStatus == 0)
    {
        uiErrorf("Validation error: account ID %d does not exist.", accountId);
        free(records);
        return;
    }
    if (ownershipStatus < 0)
    {
        uiErrorf("Authorization error: account ID %d is not owned by user '%s'.", accountId, user.name);
        free(records);
        return;
    }

    printf("1. Update country\n");
    printf("2. Update phone number\n");
    field = readInt("Choose field to update: ", 1, 2);

    if (field == 1)
    {
        while (1)
        {
            readLine("Enter new country: ", records[index].country, sizeof(records[index].country));
            if (isValidCountryInput(records[index].country, reason, sizeof(reason)))
            {
                break;
            }
            uiErrorf("Validation error: %s", reason);
        }
    }
    else
    {
        while (1)
        {
            readLine("Enter new phone number: ", records[index].phone, sizeof(records[index].phone));
            if (isValidPhoneInput(records[index].phone, reason, sizeof(reason)))
            {
                break;
            }
            uiErrorf("Validation error: %s", reason);
        }
    }

    if (!saveRecords(records, count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: failed to save account updates to '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: failed to save account updates to '%s'.", RECORDS_FILE);
#endif
        free(records);
        return;
    }

    uiSuccessf("Account %d updated successfully.", accountId);
    free(records);
}

void checkAccountDetails(struct User user)
{
    struct Record *records;
    size_t count;
    int accountId;
    int index;
    int ownershipStatus;
    struct Record record;
    char dateBuffer[32];

    uiSection("Check Account Details");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    accountId = readInt("Enter account ID: ", 1, 2147483647);
    ownershipStatus = resolveOwnedAccountIndex(records, count, accountId, user.id, &index);
    if (ownershipStatus == 0)
    {
        uiErrorf("Validation error: account ID %d does not exist.", accountId);
        free(records);
        return;
    }
    if (ownershipStatus < 0)
    {
        uiErrorf("Authorization error: account ID %d is not owned by user '%s'.", accountId, user.name);
        free(records);
        return;
    }

    record = records[index];
    formatDate(&record.creationDate, dateBuffer, sizeof(dateBuffer));

    printf("\nAccount details\n");
    printf("Account ID: %d\n", record.accountId);
    printf("Owner: %s\n", record.username);
    printf("Creation date: %s\n", dateBuffer);
    printf("Country: %s\n", record.country);
    printf("Phone: %s\n", record.phone);
    printf("Balance: $%.2f\n", record.balance);
    printf("Type: %s\n", record.accountType);

    if (strcmp(record.accountType, "current") == 0)
    {
        uiInfof("You will not get interests because the account is of type current.");
    }
    else if (strcmp(record.accountType, "savings") == 0)
    {
        double monthlyInterest = record.balance * 0.07 / 12.0;
        uiInfof("You will get $%.2f as interest on day %d of every month.", monthlyInterest, record.creationDate.day);
    }
    else
    {
        int years = 0;
        double rate = 0.0;
        double interest;
        struct Date payoutDate;
        char payoutBuffer[32];

        if (strcmp(record.accountType, "fixed01") == 0)
        {
            years = 1;
            rate = 0.04;
        }
        else if (strcmp(record.accountType, "fixed02") == 0)
        {
            years = 2;
            rate = 0.05;
        }
        else if (strcmp(record.accountType, "fixed03") == 0)
        {
            years = 3;
            rate = 0.08;
        }

        interest = record.balance * rate * years;
        addYears(&record.creationDate, years, &payoutDate);
        formatDate(&payoutDate, payoutBuffer, sizeof(payoutBuffer));

        uiInfof("You will get $%.2f as interest on %s.", interest, payoutBuffer);
    }

    free(records);
}

void checkAllAccounts(struct User user)
{
    struct Record *records;
    size_t count;
    size_t i;
    int found = 0;

    uiSection("List Owned Accounts");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    printf("\nAccounts owned by %s\n", user.name);
    for (i = 0; i < count; ++i)
    {
        char dateBuffer[32];
        if (records[i].userId != user.id)
        {
            continue;
        }

        found = 1;
        formatDate(&records[i].creationDate, dateBuffer, sizeof(dateBuffer));
        printf("-------------------------------\n");
        printf("Account ID: %d\n", records[i].accountId);
        printf("Creation date: %s\n", dateBuffer);
        printf("Country: %s\n", records[i].country);
        printf("Phone: %s\n", records[i].phone);
        printf("Balance: $%.2f\n", records[i].balance);
        printf("Type: %s\n", records[i].accountType);
    }

    if (!found)
    {
        uiInfof("No accounts found for user '%s'.", user.name);
    }

    free(records);
}

void makeTransaction(struct User user)
{
    struct Record *records;
    size_t count;
    int accountId;
    int index;
    int ownershipStatus;
    int action;
    double amount;

    uiSection("Make Transaction");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    accountId = readInt("Enter account ID: ", 1, 2147483647);
    ownershipStatus = resolveOwnedAccountIndex(records, count, accountId, user.id, &index);
    if (ownershipStatus == 0)
    {
        uiErrorf("Validation error: account ID %d does not exist.", accountId);
        free(records);
        return;
    }
    if (ownershipStatus < 0)
    {
        uiErrorf("Authorization error: account ID %d is not owned by user '%s'.", accountId, user.name);
        free(records);
        return;
    }

    if (isFixedAccountType(records[index].accountType))
    {
        uiErrorf("Validation error: transactions are not allowed for account type '%s'.", records[index].accountType);
        free(records);
        return;
    }

    printf("1. Deposit\n");
    printf("2. Withdraw\n");
    action = readInt("Choose transaction type: ", 1, 2);
    amount = readDouble("Enter amount: ", 0.01);

    if (action == 1)
    {
        records[index].balance += amount;
    }
    else
    {
        if (amount > records[index].balance)
        {
            uiErrorf("Validation error: insufficient balance. Requested $%.2f, available $%.2f.", amount, records[index].balance);
            free(records);
            return;
        }
        records[index].balance -= amount;
    }

    if (!saveRecords(records, count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: failed to save transaction to '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: failed to save transaction to '%s'.", RECORDS_FILE);
#endif
        free(records);
        return;
    }

    uiSuccessf("Transaction successful. New balance: $%.2f", records[index].balance);
    free(records);
}

void removeExistingAccount(struct User user)
{
    struct Record *records;
    size_t count;
    int accountId;
    int index;
    int ownershipStatus;
    size_t i;

    uiSection("Remove Existing Account");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    accountId = readInt("Enter account ID to remove: ", 1, 2147483647);
    ownershipStatus = resolveOwnedAccountIndex(records, count, accountId, user.id, &index);
    if (ownershipStatus == 0)
    {
        uiErrorf("Validation error: account ID %d does not exist.", accountId);
        free(records);
        return;
    }
    if (ownershipStatus < 0)
    {
        uiErrorf("Authorization error: account ID %d is not owned by user '%s'.", accountId, user.name);
        free(records);
        return;
    }

    for (i = (size_t)index; i + 1 < count; ++i)
    {
        records[i] = records[i + 1];
    }
    count--;

    if (!saveRecords(records, count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: failed to persist account removal in '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: failed to persist account removal in '%s'.", RECORDS_FILE);
#endif
        free(records);
        return;
    }

    uiSuccessf("Account %d removed successfully.", accountId);
    free(records);
}

void transferOwnership(struct User user)
{
    struct Record *records;
    size_t count;
    int accountId;
    int index;
    int ownershipStatus;
    char targetName[64];
    struct User targetUser;

    uiSection("Transfer Ownership");

    if (!loadRecords(&records, &count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: unable to read account records from '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: unable to read account records from '%s'.", RECORDS_FILE);
#endif
        return;
    }

    accountId = readInt("Enter account ID to transfer: ", 1, 2147483647);
    ownershipStatus = resolveOwnedAccountIndex(records, count, accountId, user.id, &index);
    if (ownershipStatus == 0)
    {
        uiErrorf("Validation error: account ID %d does not exist.", accountId);
        free(records);
        return;
    }
    if (ownershipStatus < 0)
    {
        uiErrorf("Authorization error: account ID %d is not owned by user '%s'.", accountId, user.name);
        free(records);
        return;
    }

    readLine("Enter target username: ", targetName, sizeof(targetName));
    if (!findUserByName(targetName, &targetUser))
    {
        uiErrorf("Validation error: target username '%s' does not exist.", targetName);
        free(records);
        return;
    }

    if (targetUser.id == user.id)
    {
        uiErrorf("Validation error: account is already owned by this user.");
        free(records);
        return;
    }

    records[index].userId = targetUser.id;
    strncpy(records[index].username, targetUser.name, sizeof(records[index].username) - 1);
    records[index].username[sizeof(records[index].username) - 1] = '\0';

    if (!saveRecords(records, count))
    {
#ifdef USE_SQLITE
        uiErrorf("System error: failed to transfer ownership in '%s'.", DATABASE_FILE);
#else
        uiErrorf("System error: failed to transfer ownership in '%s'.", RECORDS_FILE);
#endif
        free(records);
        return;
    }

    uiSuccessf("Ownership transferred to %s.", targetUser.name);
    uiInfof("Notification: %s has received account %d.", targetUser.name, records[index].accountId);
    free(records);
}
