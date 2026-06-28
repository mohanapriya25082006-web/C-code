#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Account {
    int accNo;
    char name[50];
    float balance;
};

void createAccount();
void displayAccounts();
void deposit();
void withdraw();
void searchAccount();

int main() {
    int choice;

    while (1) {
        printf("\n====== BANK MANAGEMENT SYSTEM ======\n");
        printf("1. Create Account\n");
        printf("2. Display All Accounts\n");
        printf("3. Deposit Money\n");
        printf("4. Withdraw Money\n");
        printf("5. Search Account\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                displayAccounts();
                break;
            case 3:
                deposit();
                break;
            case 4:
                withdraw();
                break;
            case 5:
                searchAccount();
                break;
            case 6:
                printf("Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}

void createAccount() {
    FILE *fp = fopen("bank.dat", "ab");
    struct Account a;

    printf("Enter Account Number: ");
    scanf("%d", &a.accNo);

    printf("Enter Customer Name: ");
    scanf(" %[^\n]", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("Account Created Successfully!\n");
}

void displayAccounts() {
    FILE *fp = fopen("bank.dat", "rb");
    struct Account a;

    if (fp == NULL) {
        printf("No records found!\n");
        return;
    }

    printf("\nAcc No\tCustomer Name\t\tBalance\n");
    printf("---------------------------------------------\n");

    while (fread(&a, sizeof(a), 1, fp)) {
        printf("%d\t%-20s%.2f\n", a.accNo, a.name, a.balance);
    }

    fclose(fp);
}

void deposit() {
    FILE *fp = fopen("bank.dat", "rb+");
    struct Account a;
    int acc;
    float amount;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == acc) {
            printf("Enter Deposit Amount: ");
            scanf("%f", &amount);

            a.balance += amount;

            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("Deposit Successful!\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}

void withdraw() {
    FILE *fp = fopen("bank.dat", "rb+");
    struct Account a;
    int acc;
    float amount;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == acc) {
            printf("Enter Withdrawal Amount: ");
            scanf("%f", &amount);

            if (amount <= a.balance) {
                a.balance -= amount;
                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);
                printf("Withdrawal Successful!\n");
            } else {
                printf("Insufficient Balance!\n");
            }

            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}

void searchAccount() {
    FILE *fp = fopen("bank.dat", "rb");
    struct Account a;
    int acc;
    int found = 0;

    printf("Enter Account Number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.accNo == acc) {
            printf("\nAccount Found\n");
            printf("Account No : %d\n", a.accNo);
            printf("Name       : %s\n", a.name);
            printf("Balance    : %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("Account Not Found!\n");

    fclose(fp);
}