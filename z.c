#include <stdio.h>
#include <stdlib.h>

struct account {
    int acc_no;
    char name[30];
    float balance;
};

void createAccount();
void showAccounts();
void searchAccount();
void deposit();
void withdraw();
void transfer();
void deleteAccount();

int main() {
    int choice;

    while (1) {
        printf("\n\n===== BANKING SYSTEM MENU =====");
        printf("\n1. Create New Account");
        printf("\n2. Show All Accounts");
        printf("\n3. Search Account");
        printf("\n4. Deposit Money");
        printf("\n5. Withdraw Money");
        printf("\n6. Transfer Money");
        printf("\n7. Delete Account");
        printf("\n8. Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: showAccounts(); break;
            case 3: searchAccount(); break;
            case 4: deposit(); break;
            case 5: withdraw(); break;
            case 6: transfer(); break;
            case 7: deleteAccount(); break;
            case 8: exit(0);
            default: printf("\nInvalid choice!");
        }
    }

    return 0;
}

// ---------------- CREATE ACCOUNT ----------------
void createAccount() {
    FILE *fp;
    struct account a;

    fp = fopen("bank.dat", "ab");

    if (fp == NULL) {
        printf("File cannot be opened!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &a.acc_no);

    printf("Enter Name: ");
    scanf("%s", a.name);

    printf("Enter Initial Balance: ");
    scanf("%f", &a.balance);

    fwrite(&a, sizeof(a), 1, fp);
    fclose(fp);

    printf("\nAccount created successfully!\n");
}

// ---------------- SHOW ALL ACCOUNTS ----------------
void showAccounts() {
    FILE *fp;
    struct account a;

    fp = fopen("bank.dat", "rb");

    if (fp == NULL) {
        printf("\nNo accounts found!\n");
        return;
    }

    printf("\nAcc No\tName\tBalance\n");
    printf("-----------------------------\n");

    while (fread(&a, sizeof(a), 1, fp)) {
        printf("%d\t%s\t%.2f\n", a.acc_no, a.name, a.balance);
    }

    fclose(fp);
}

// ---------------- SEARCH ACCOUNT ----------------
void searchAccount() {
    FILE *fp;
    struct account a;
    int acc, found = 0;

    fp = fopen("bank.dat", "rb");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter account number to search: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            printf("\nAccount Found!");
            printf("\nAccount No: %d", a.acc_no);
            printf("\nName      : %s", a.name);
            printf("\nBalance   : %.2f\n", a.balance);
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nInvalid account number!\n");

    fclose(fp);
}

// ---------------- DEPOSIT ----------------
void deposit() {
    FILE *fp;
    struct account a;
    int acc, found = 0;
    float amt;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            printf("Enter amount to deposit: ");
            scanf("%f", &amt);

            a.balance += amt;
            fseek(fp, -sizeof(a), SEEK_CUR);
            fwrite(&a, sizeof(a), 1, fp);

            printf("\nDeposit successful!\nBalance updated.\n");
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nInvalid account number!\n");

    fclose(fp);
}

// ---------------- WITHDRAW ----------------
void withdraw() {
    FILE *fp;
    struct account a;
    int acc, found = 0;
    float amt;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter account number: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == acc) {
            printf("Enter amount to withdraw: ");
            scanf("%f", &amt);

            if (amt > a.balance) {
                printf("\nInsufficient balance!\n");
            } else {
                a.balance -= amt;
                fseek(fp, -sizeof(a), SEEK_CUR);
                fwrite(&a, sizeof(a), 1, fp);
                printf("\nWithdraw successful!\nBalance updated.\n");
            }
            found = 1;
            break;
        }
    }

    if (!found)
        printf("\nInvalid account number!\n");

    fclose(fp);
}

// ---------------- TRANSFER ----------------
void transfer() {
    FILE *fp, *temp;
    struct account a;
    int from, to;
    float amt;
    int found1 = 0, found2 = 0;

    fp = fopen("bank.dat", "rb+");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter sender account number: ");
    scanf("%d", &from);

    printf("Enter receiver account number: ");
    scanf("%d", &to);

    printf("Enter amount to transfer: ");
    scanf("%f", &amt);

    temp = fopen("temp.dat", "wb");

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no == from) {
            if (a.balance >= amt) {
                a.balance -= amt;
                found1 = 1;
            } else {
                printf("\nInsufficient balance!\n");
                fclose(fp);
                fclose(temp);
                remove("temp.dat");
                return;
            }
        }

        if (a.acc_no == to) {
            a.balance += amt;
            found2 = 1;
        }

        fwrite(&a, sizeof(a), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    if (found1 && found2) {
        remove("bank.dat");
        rename("temp.dat", "bank.dat");
        printf("\nTransfer completed successfully!\n");
    } else {
        remove("temp.dat");
        printf("\nInvalid account number!\n");
    }
}

// ---------------- DELETE ACCOUNT ----------------
void deleteAccount() {
    FILE *fp, *temp;
    struct account a;
    int acc, found = 0;

    fp = fopen("bank.dat", "rb");
    temp = fopen("temp.dat", "wb");

    if (fp == NULL) {
        printf("\nNo file found!\n");
        return;
    }

    printf("\nEnter account number to delete: ");
    scanf("%d", &acc);

    while (fread(&a, sizeof(a), 1, fp)) {
        if (a.acc_no != acc) {
            fwrite(&a, sizeof(a), 1, temp);
        } else {
            found = 1;
        }
    }

    fclose(fp);
    fclose(temp);

    remove("bank.dat");
    rename("temp.dat", "bank.dat");

    if (found)
        printf("\nAccount deleted successfully!\n");
    else
        printf("\nInvalid account number!\n");
}
