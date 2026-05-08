#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct {
    int accNo;
    char name[50];
    float balance;
} Account;

Account accounts[MAX];
int count = 0;

void createAccount();
void deposit();
void withdraw();
void checkBalance();
void displayAccounts();
void loadData();
void saveData();

int main() {
    int choice;

    loadData();

    while (1) {
        printf("\n\n🏦 MINI BANK SYSTEM 🏦\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. Display All Accounts\n");
        printf("6. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5: displayAccounts(); break;
            case 6:
                saveData();
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }
}


void createAccount() {
    Account a;

    a.accNo = count + 1;

    printf("Enter name: ");
    scanf("%s", a.name);

    a.balance = 0;

    accounts[count++] = a;

    printf("Account created successfully! Account No: %d\n", a.accNo);
}


void deposit() {
    int acc;
    float amt;

    printf("Enter account number: ");
    scanf("%d", &acc);

    printf("Enter amount: ");
    scanf("%f", &amt);

    if (acc <= 0 || acc > count) {
        printf("Invalid account!\n");
        return;
    }

    accounts[acc - 1].balance += amt;

    printf("Money deposited successfully!\n");
}


void withdraw() {
    int acc;
    float amt;

    printf("Enter account number: ");
    scanf("%d", &acc);

    printf("Enter amount: ");
    scanf("%f", &amt);

    if (acc <= 0 || acc > count) {
        printf("Invalid account!\n");
        return;
    }

    if (accounts[acc - 1].balance < amt) {
        printf("Insufficient balance!\n");
        return;
    }

    accounts[acc - 1].balance -= amt;

    printf("Withdrawal successful!\n");
}


void checkBalance() {
    int acc;

    printf("Enter account number: ");
    scanf("%d", &acc);

    if (acc <= 0 || acc > count) {
        printf("Invalid account!\n");
        return;
    }

    printf("Name: %s\n", accounts[acc - 1].name);
    printf("Balance: %.2f\n", accounts[acc - 1].balance);
}


void displayAccounts() {
    printf("\nAll Accounts:\n");

    for (int i = 0; i < count; i++) {
        printf("Acc No: %d | Name: %s | Balance: %.2f\n",
               accounts[i].accNo,
               accounts[i].name,
               accounts[i].balance);
    }
}


void saveData() {
    FILE *fp = fopen("bank.txt", "w");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d %s %.2f\n",
                accounts[i].accNo,
                accounts[i].name,
                accounts[i].balance);
    }

    fclose(fp);
}


void loadData() {
    FILE *fp = fopen("bank.txt", "r");

    if (fp == NULL) return;

    while (fscanf(fp, "%d %s %f",
                  &accounts[count].accNo,
                  accounts[count].name,
                  &accounts[count].balance) != EOF) {
        count++;
    }

    fclose(fp);
}