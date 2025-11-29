#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 50
#define MAX_ACCOUNTS 50

typedef struct {
    char type[20];
    float amount;
    char date[20];
} Transaction;

typedef struct {
    int accountNumber;
    char name[50];
    char accountType[20];
    float balance;
    float interestRate;
    float minBalance;
    char creationDate[20];
    char lastTransactionDate[20];
    Transaction transactions[MAX_TRANSACTIONS];
    int transactionCount;
} Account;

void getCurrentDate(char *dateStr) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(dateStr, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon+1, tm.tm_year+1900);
}

void createAccount(Account *acc, int accountNumber) {
    (*acc).accountNumber = accountNumber;
    printf("Enter account holder name: ");
    scanf(" %[^\n]s", (*acc).name);
    int choice;
    printf("Select account type: 1. Savings 2. Current 3. Fixed Deposit: ");
    scanf("%d", &choice);
    if (choice == 1) {
        strcpy((*acc).accountType, "Savings");
        (*acc).minBalance = 1000;
        (*acc).interestRate = 4.0;
    } else if (choice == 2) {
        strcpy((*acc).accountType, "Current");
        (*acc).minBalance = 5000;
        (*acc).interestRate = 0.0;
    } else {
        strcpy((*acc).accountType, "Fixed Deposit");
        (*acc).minBalance = 10000;
        (*acc).interestRate = 7.0;
    }
    (*acc).balance = (*acc).minBalance;
    getCurrentDate((*acc).creationDate);
    strcpy((*acc).lastTransactionDate, (*acc).creationDate);
    (*acc).transactionCount = 0;
    printf("Account created successfully! Account Number: %d\n", (*acc).accountNumber);
}

void addTransaction(Account *acc, char *type, float amount) {
    if ((*acc).transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction history full!\n");
        return;
    }
    int i = (*acc).transactionCount;
    strcpy((*acc).transactions[i].type, type);
    (*acc).transactions[i].amount = amount;
    getCurrentDate((*acc).transactions[i].date);
    strcpy((*acc).lastTransactionDate, (*acc).transactions[i].date);
    (*acc).transactionCount++;
}

void deposit(Account *acc, float amount) {
    (*acc).balance += amount;
    addTransaction(acc, "Deposit", amount);
    printf("Deposited $%.2f successfully. New balance: $%.2f\n", amount, (*acc).balance);
}

void withdraw(Account *acc, float amount) {
    if ((*acc).balance - amount < (*acc).minBalance) {
        printf("Cannot withdraw $%.2f. Minimum balance requirement: $%.2f\n", amount, (*acc).minBalance);
        return;
    }
    (*acc).balance -= amount;
    addTransaction(acc, "Withdrawal", amount);
    printf("Withdrawn $%.2f successfully. New balance: $%.2f\n", amount, (*acc).balance);
}

void displayAccount(Account *acc) {
    printf("\nAccount Number: %d\n", (*acc).accountNumber);
    printf("Name: %s\n", (*acc).name);
    printf("Account Type: %s\n", (*acc).accountType);
    printf("Balance: $%.2f\n", (*acc).balance);
    printf("Interest Rate: %.2f%%\n", (*acc).interestRate);
    printf("Minimum Balance: $%.2f\n", (*acc).minBalance);
    printf("Account Creation Date: %s\n", (*acc).creationDate);
    printf("Last Transaction Date: %s\n", (*acc).lastTransactionDate);
    printf("Transaction History:\n");
    for (int i = 0; i < (*acc).transactionCount; i++) {
        printf("%s of $%.2f on %s\n",
               (*acc).transactions[i].type,
               (*acc).transactions[i].amount,
               (*acc).transactions[i].date);
    }
}

int main() {
    Account accounts[MAX_ACCOUNTS];
    int accountCount = 0;
    int choice;
    do {
        printf("\n--- Bank Account Management ---\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Display Account Info\n");
        printf("0. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        if (choice == 1) {
            createAccount(&accounts[accountCount], accountCount+1);
            accountCount++;
        } else if (choice == 2) {
            int accNum;
            float amt;
            printf("Enter account number: ");
            scanf("%d", &accNum);
            printf("Enter amount to deposit: ");
            scanf("%f", &amt);
            deposit(&accounts[accNum-1], amt);
        } else if (choice == 3) {
            int accNum;
            float amt;
            printf("Enter account number: ");
            scanf("%d", &accNum);
            printf("Enter amount to withdraw: ");
            scanf("%f", &amt);
            withdraw(&accounts[accNum-1], amt);
        } else if (choice == 4) {
            int accNum;
            printf("Enter account number: ");
            scanf("%d", &accNum);
            displayAccount(&accounts[accNum-1]);
        }
    } while (choice != 0);
    printf("Exiting system...\n");
    return 0;
}
