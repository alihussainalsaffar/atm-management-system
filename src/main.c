#include <stdio.h>
#include <stdlib.h>

#include "header.h"

void mainMenu(struct User user)
{
    int running = 1;
    while (running)
    {
        int option;

        uiBanner("ATM Management Dashboard");
        uiInfof("Logged in as: %s", user.name);
        uiInfof("Storage backend: %s", storageBackendName());

        printf("1. Create a new account\n");
        printf("2. Update account information\n");
        printf("3. Check account details\n");
        printf("4. Check list of owned accounts\n");
        printf("5. Make transaction\n");
        printf("6. Remove existing account\n");
        printf("7. Transfer ownership\n");
        printf("8. Logout\n");
        printf("9. Exit\n");

        option = readInt("Choose an option: ", 1, 9);
        switch (option)
        {
        case 1:
            createNewAcc(user);
            break;
        case 2:
            updateAccountInformation(user);
            break;
        case 3:
            checkAccountDetails(user);
            break;
        case 4:
            checkAllAccounts(user);
            break;
        case 5:
            makeTransaction(user);
            break;
        case 6:
            removeExistingAccount(user);
            break;
        case 7:
            transferOwnership(user);
            break;
        case 8:
            uiInfof("Logged out from user '%s'.", user.name);
            running = 0;
            break;
        case 9:
            uiInfof("Goodbye.");
            exit(0);
            break;
        default:
            break;
        }
    }
}

int main(void)
{
    ensureDataFiles();

    while (1)
    {
        int option;
        struct User loggedUser;

        uiBanner("ATM Management System");
        uiInfof("Storage backend: %s", storageBackendName());

        printf("1. Login\n");
        printf("2. Register\n");
        printf("3. Exit\n");

        option = readInt("Choose an option: ", 1, 3);
        if (option == 1)
        {
            if (loginMenu(&loggedUser))
            {
                mainMenu(loggedUser);
            }
        }
        else if (option == 2)
        {
            registerMenu();
        }
        else
        {
            uiInfof("Goodbye.");
            return 0;
        }
    }
}
