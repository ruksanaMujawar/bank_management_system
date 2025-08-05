#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for a bank account
struct Account {
    int accountNumber;
    char name[50];
    float balance;
};

// Function declarations
void createAccount();
void deposit();
void withdraw();
void checkBalance();
void displayAccount(int accountNumber);
void listAccounts();
void modifyAccount(int accountNumber);

FILE *file;

int main() {
    int choice;

    while (1) {
        printf("\n===== Bank Management System =====\n");
        printf("1. Create Account\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Check Balance\n");
        printf("5. List All Accounts\n");
        printf("6. Modify Account\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: checkBalance(); break;
            case 5: listAccounts(); break;
            case 6: {
                int accountNumber;
                printf("Enter account number to modify: ");
                scanf("%d", &accountNumber);
                modifyAccount(accountNumber);
                break;
            }
            case 7: exit(0);
            default: printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}

void createAccount() {
    struct Account account;
    file = fopen("accounts.dat", "ab");  // Open in append mode
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    printf("\nEnter Account Number: ");
    scanf("%d", &account.accountNumber);
    getchar();  // To consume the newline character left by scanf
    printf("Enter Account Holder Name: ");
    fgets(account.name, sizeof(account.name), stdin);
    account.name[strcspn(account.name, "\n")] = 0;  // Remove newline character from name
    account.balance = 0;  // Initially, the balance is zero

    fwrite(&account, sizeof(struct Account), 1, file);
    fclose(file);
    printf("Account created successfully!\n");
}

void deposit() {
    int accountNumber;
    float amount;
    int found = 0;
    struct Account account;
    file = fopen("accounts.dat", "rb+");  // Open file for reading and writing
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);
    printf("Enter Amount to Deposit: ");
    scanf("%f", &amount);

    while (fread(&account, sizeof(struct Account), 1, file)) {
        if (account.accountNumber == accountNumber) {
            account.balance += amount;  // Update balance
            fseek(file, -sizeof(struct Account), SEEK_CUR);  // Move the pointer back to the correct place
            fwrite(&account, sizeof(struct Account), 1, file);  // Write updated account data
            found = 1;
            break;
        }
    }

    fclose(file);

    if (found) {
        printf("Amount deposited successfully! New balance: %.2f\n", account.balance);
    } else {
        printf("Account not found.\n");
    }
}

void withdraw() {
    int accountNumber;
    float amount;
    int found = 0;
    struct Account account;
    file = fopen("accounts.dat", "rb+");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);
    printf("Enter Amount to Withdraw: ");
    scanf("%f", &amount);

    while (fread(&account, sizeof(struct Account), 1, file)) {
        if (account.accountNumber == accountNumber) {
            if (account.balance >= amount) {
                account.balance -= amount;  // Update balance
                fseek(file, -sizeof(struct Account), SEEK_CUR);  // Move the pointer back to the correct place
                fwrite(&account, sizeof(struct Account), 1, file);  // Write updated account data
                found = 1;
                printf("Amount withdrawn successfully! New balance: %.2f\n", account.balance);
            } else {
                printf("Insufficient funds.\n");
            }
            break;
        }
    }

    fclose(file);

    if (!found) {
        printf("Account not found.\n");
    }
}

void checkBalance() {
    int accountNumber;
    int found = 0;
    struct Account account;
    file = fopen("accounts.dat", "rb");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\nEnter Account Number: ");
    scanf("%d", &accountNumber);

    while (fread(&account, sizeof(struct Account), 1, file)) {
        if (account.accountNumber == accountNumber) {
            printf("Account Number: %d\n", account.accountNumber);
            printf("Account Holder: %s\n", account.name);
            printf("Current Balance: %.2f\n", account.balance);
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found) {
        printf("Account not found.\n");
    }
}

void listAccounts() {
    struct Account account;
    file = fopen("accounts.dat", "rb");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    printf("\n===== All Accounts =====\n");
    while (fread(&account, sizeof(struct Account), 1, file)) {
        printf("\nAccount Number: %d\n", account.accountNumber);
        printf("Account Holder: %s\n", account.name);
        printf("Balance: %.2f\n", account.balance);
    }

    fclose(file);
}

void modifyAccount(int accountNumber) {
    int found = 0;
    struct Account account;
    file = fopen("accounts.dat", "rb+");  // Open in read and write mode
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }

    while (fread(&account, sizeof(struct Account), 1, file)) {
        if (account.accountNumber == accountNumber) {
            printf("\nAccount found! Modifying account...\n");
            printf("Enter new name: ");
            getchar();  // Consume the newline character
            fgets(account.name, sizeof(account.name), stdin);
            account.name[strcspn(account.name, "\n")] = 0;  // Remove newline character
            fseek(file, -sizeof(struct Account), SEEK_CUR);  // Move pointer back to the correct position
            fwrite(&account, sizeof(struct Account), 1, file);  // Update account data
            found = 1;
            break;
        }
    }

    fclose(file);

    if (!found) {
        printf("Account not found.\n");
    } else {
        printf("Account modified successfully.\n");
    }