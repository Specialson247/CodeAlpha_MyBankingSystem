#include <stdio.h>

struct Account
{
    int accountNumber;
    char accountName[50];
    float balance;
};

void saveAccount(struct Account *acc)
{
    FILE *file;

    file = fopen("account.dat", "wb");

    if (file == NULL)
    {
        printf("Error saving account!\n");
        return;
    }

    fwrite(acc, sizeof(struct Account), 1, file);

    fclose(file);
}

void loadAccount(struct Account *acc)
{
    FILE *file;

    file = fopen("account.dat", "rb");

    if (file == NULL)
    {
        return;
    }

    fread(acc, sizeof(struct Account), 1, file);

    fclose(file);
}

void deposit(struct Account *acc)
{
    float amount;

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);

    if (amount > 0)
    {
        acc->balance += amount;

        printf("Deposit successful!\n");
        printf("New balance: %.2f\n", acc->balance);

        saveAccount(acc);
    }
    else
    {
        printf("Invalid amount!\n");
    }
}

void withdraw(struct Account *acc)
{
    float amount;

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);

    if (amount <= 0)
    {
        printf("Invalid amount!\n");
    }
    else if (amount > acc->balance)
    {
        printf("Insufficient balance!\n");
    }
    else
    {
        acc->balance -= amount;

        printf("Withdrawal successful!\n");
        printf("New balance: %.2f\n", acc->balance);

        saveAccount(acc);
    }
}

void balanceEnquiry(struct Account *acc)
{
    printf("\n===== BALANCE ENQUIRY =====\n");
    printf("Account Balance: %.2f\n", acc->balance);
}

int main()
{
    struct Account myAccount = {0, "", 0.0};
    int choice;

    loadAccount(&myAccount);

    do
    {
        printf("\n===== MY BANKING SYSTEM =====\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Balance Enquiry\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1)
        {
            deposit(&myAccount);
        }
        else if (choice == 2)
        {
            withdraw(&myAccount);
        }
        else if (choice == 3)
        {
            balanceEnquiry(&myAccount);
        }
        else if (choice == 4)
        {
            printf("Thank you for banking with us!\n");
        }
        else
        {
            printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}