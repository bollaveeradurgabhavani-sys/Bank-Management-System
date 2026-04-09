#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

// Create account
void createAccount() {
    struct Account acc;
    FILE *fp = fopen("bank.txt", "ab");

    printf("Enter Account Number: ");
    scanf("%d", &acc.accNo);

    printf("Enter Name: ");
    scanf(" %[^\n]", acc.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &acc.balance);

    fwrite(&acc, sizeof(acc), 1, fp);
    fclose(fp);

    printf("Account Created Successfully!\n");
}

// Display all accounts
void displayAccounts() {
    struct Account acc;
    FILE *fp = fopen("bank.txt", "rb");

    printf("\n--- Account Details ---\n");
    while (fread(&acc, sizeof(acc), 1, fp)) {
        printf("Acc No: %d\nName: %s\nBalance: %.2f\n\n",
               acc.accNo, acc.name, acc.balance);
    }
    fclose(fp);
}

// Deposit money
void deposit() {
    int accNo;
    float amount;
    struct Account acc;
    FILE *fp = fopen("bank.txt", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("Enter Amount to Deposit: ");
            scanf("%f", &amount);

            acc.balance += amount;
            fseek(fp, -sizeof(acc), SEEK_CUR);
            fwrite(&acc, sizeof(acc), 1, fp);

            printf("Amount Deposited Successfully!\n");
            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}

// Withdraw money
void withdraw() {
    int accNo;
    float amount;
    struct Account acc;
    FILE *fp = fopen("bank.txt", "rb+");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("Enter Amount to Withdraw: ");
            scanf("%f", &amount);

            if (amount > acc.balance) {
                printf("Insufficient Balance!\n");
            } else {
                acc.balance -= amount;
                fseek(fp, -sizeof(acc), SEEK_CUR);
                fwrite(&acc, sizeof(acc), 1, fp);
                printf("Withdrawal Successful!\n");
            }
            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}

// Check balance
void checkBalance() {
    int accNo;
    struct Account acc;
    FILE *fp = fopen("bank.txt", "rb");

    printf("Enter Account Number: ");
    scanf("%d", &accNo);

    while (fread(&acc, sizeof(acc), 1, fp)) {
        if (acc.accNo == accNo) {
            printf("Name: %s\nBalance: %.2f\n",
                   acc.name, acc.balance);
            fclose(fp);
            return;
        }
    }

    printf("Account Not Found!\n");
    fclose(fp);
}

int main() {
    int choice;

    while (1) {
        printf("\n--- Bank Management System ---\n");
        printf("1. Create Account\n");
        printf("2. Display Accounts\n");
        printf("3. Deposit\n");
        printf("4. Withdraw\n");
        printf("5. Check Balance\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: displayAccounts(); break;
            case 3: deposit(); break;
            case 4: withdraw(); break;
            case 5: checkBalance(); break;
            case 6: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }

    return 0;
}
