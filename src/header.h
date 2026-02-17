#ifndef ATM_HEADER_H
#define ATM_HEADER_H

#include <stddef.h>

#define USERS_FILE "data/users.txt"
#define RECORDS_FILE "data/records.txt"
#define DATABASE_FILE "data/atm.db"

#define PASSWORD_HASH_PREFIX "sha256$"
#define PASSWORD_HASH_LENGTH 72

struct Date
{
    int month;
    int day;
    int year;
};

struct Record
{
    int id;
    int userId;
    char username[64];
    int accountId;
    struct Date creationDate;
    char country[64];
    char phone[32];
    double balance;
    char accountType[16];
};

struct User
{
    int id;
    char name[64];
    char password[PASSWORD_HASH_LENGTH];
};

void ensureDataFiles(void);
const char *storageBackendName(void);

void trimNewline(char *text);
void readLine(const char *prompt, char *buffer, size_t size);
int readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double minValue);
int parseDate(const char *value, struct Date *date);
void formatDate(const struct Date *date, char *buffer, size_t size);
void addYears(const struct Date *input, int years, struct Date *output);

int isValidAccountType(const char *accountType);
int isFixedAccountType(const char *accountType);

int findUserByName(const char *name, struct User *outUser);
int authenticateUser(const char *name, const char *password, struct User *outUser);
int registerUser(const char *name, const char *password, struct User *outUser);
int loginMenu(struct User *loggedUser);
int registerMenu(void);

int loadRecords(struct Record **records, size_t *count);
int saveRecords(const struct Record *records, size_t count);
int appendRecord(const struct Record *record);
int getNextRecordId(const struct Record *records, size_t count);
int findRecordIndexByAccountId(const struct Record *records, size_t count, int accountId);

void uiClearScreen(void);
void uiBanner(const char *title);
void uiSection(const char *title);
void uiInfof(const char *fmt, ...);
void uiSuccessf(const char *fmt, ...);
void uiWarnf(const char *fmt, ...);
void uiErrorf(const char *fmt, ...);

void hashPasswordSha256(const char *password, char outHash[PASSWORD_HASH_LENGTH]);
int isPasswordHashFormat(const char *storedPassword);
int verifyPassword(const char *inputPassword, const char *storedPassword);

void mainMenu(struct User user);
void createNewAcc(struct User user);
void updateAccountInformation(struct User user);
void checkAccountDetails(struct User user);
void checkAllAccounts(struct User user);
void makeTransaction(struct User user);
void removeExistingAccount(struct User user);
void transferOwnership(struct User user);

#endif
