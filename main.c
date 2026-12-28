
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ACCOUNT_FILE "accounts.dat"
#define HISTORY_FILE "transactions.txt"

typedef struct {
    int accNo;
    char name[50];
    char pin[20];
    double balance;
} Account;

// Function declarations
void createAccount();
void login();
void deposit(Account *acc);
void withdraw(Account *acc);
void checkBalance(Account acc);
void displayDetails(Account acc);
void changePin(Account *acc);
void saveAccount(Account acc);
void transactionLog(int accNo, const char *type, double amount);

// Find account by account number
int findAccount(int accNo, Account *acc) {
    FILE *fp = fopen(ACCOUNT_FILE, "rb");

    if (fp == NULL)
        return 0;

    while (fread(acc, sizeof(Account), 1, fp)) {
        if (acc->accNo == accNo) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

// Update account details
void saveAccount(Account acc) {
    FILE *fp = fopen(ACCOUNT_FILE, "rb");
    FILE *temp = fopen("temp.dat", "wb");
    Account current;

    if (temp == NULL) {
        printf("File error!\n");
        if (fp) fclose(fp);
        return;
    }

    int found = 0;

    if (fp != NULL) {
        while (fread(&current, sizeof(Account), 1, fp)) {
            if (current.accNo == acc.accNo) {
                fwrite(&acc, sizeof(Account), 1, temp);
                found = 1;
            } else {
                fwrite(&current, sizeof(Account), 1, temp);
            }
        }
        fclose(fp);
    }

    fclose(temp);

    if (found) {
        remove(ACCOUNT_FILE);
        rename("temp.dat", ACCOUNT_FILE);
    } else {
        remove("temp.dat");
        printf("Account update failed!\n");
    }
}

// Transaction history
void transactionLog(int accNo, const char *type,
                    double amount) {
    FILE *fp = fopen(HISTORY_FILE, "a");

    if (fp == NULL)
        return;

    time_t now = time(NULL);

    fprintf(fp, "Account: %d | %s | Amount: %.2f | %s",
            accNo, type, amount, ctime(&now));

    fclose(fp);
}

// Create new account
void createAccount() {
    Account acc, temp;

    FILE *fp = fopen(ACCOUNT_FILE, "ab");

    if (fp == NULL) {
        printf("Unable to open file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &acc.accNo);

    if (acc.accNo <= 0 || findAccount(acc.accNo, &temp)) {
        printf("Invalid or existing account number!\n");
        fclose(fp);
        return;
    }

    printf("Enter Account Holder Name: ");
    scanf(" %49[^\n]", acc.name);

    printf("Create PIN (4-19 characters): ");
    scanf("%19s", acc.pin);

    if (strlen(acc.pin) < 4) {
        printf("PIN must contain at least 4 characters!\n");
        fclose(fp);
        return;
    }

    acc.balance = 0.0;

    fwrite(&acc, sizeof(Account), 1, fp);
    fclose(fp);

    printf("\nAccount created successfully!\n");
}

// Login
void login() {
    int accNo;
    char pin[20];
    Account acc;

    printf("\nEnter Account Number: ");
    scanf("%d", &accNo);

    printf("Enter PIN: ");
    scanf("%19s", pin);

    if (!findAccount(accNo, &acc) ||
        strcmp(acc.pin, pin) != 0) {
        printf("\nInvalid account number or PIN!\n");
        return;
    }

    printf("\nLogin successful! Welcome %s\n", acc.name);

    int choice;

    do {
        printf("\n===== ACCOUNT MENU =====\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Check Balance\n");
        printf("4. Account Details\n");
        printf("5. Change PIN\n");
        printf("6. Logout\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                deposit(&acc);
                break;

            case 2:
                withdraw(&acc);
                break;

            case 3:
                checkBalance(acc);
                break;

            case 4:
                displayDetails(acc);
                break;

            case 5:
                changePin(&acc);
                break;

            case 6:
                printf("Logged out successfully!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);
}

// Deposit
void deposit(Account *acc) {
    double amount;

    printf("Enter deposit amount: ");
    scanf("%lf", &amount);

    if (amount <= 0 || amount > 1000000000.0) {
        printf("Invalid amount!\n");
        return;
    }

    acc->balance += amount;
    saveAccount(*acc);

    transactionLog(acc->accNo, "DEPOSIT", amount);

    printf("Deposit successful!\n");
}

// Withdraw
void withdraw(Account *acc) {
    double amount;

    printf("Enter withdrawal amount: ");
    scanf("%lf", &amount);

    if (amount <= 0 || amount > acc->balance) {
        printf("Invalid amount or insufficient balance!\n");
        return;
    }

    acc->balance -= amount;
    saveAccount(*acc);

    transactionLog(acc->accNo, "WITHDRAWAL", amount);

    printf("Withdrawal successful!\n");
}

// Balance enquiry
void checkBalance(Account acc) {
    printf("\nAvailable Balance: Rs. %.2f\n", acc.balance);
}

// Account details
void displayDetails(Account acc) {
    printf("\n===== ACCOUNT DETAILS =====\n");
    printf("Account Number: %d\n", acc.accNo);
    printf("Account Holder: %s\n", acc.name);
    printf("Balance: Rs. %.2f\n", acc.balance);
}

// Change PIN
void changePin(Account *acc) {
    char oldPin[20], newPin[20];

    printf("Enter old PIN: ");
    scanf("%19s", oldPin);

    if (strcmp(oldPin, acc->pin) != 0) {
        printf("Incorrect PIN!\n");
        return;
    }

    printf("Enter new PIN: ");
    scanf("%19s", newPin);

    if (strlen(newPin) < 4) {
        printf("PIN must contain at least 4 characters!\n");
        return;
    }

    strcpy(acc->pin, newPin);
    saveAccount(*acc);

    printf("PIN changed successfully!\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n================================\n");
        printf("     BANK MANAGEMENT SYSTEM\n");
        printf("================================\n");

        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            return 1;
        }

        switch (choice) {
            case 1:
                createAccount();
                break;

            case 2:
                login();
                break;

            case 3:
                printf("Thank you for using our bank!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 3);

    return 0;
}
