#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define CUSTOMER_FILE "customers.dat"
#define TRANSACTION_FILE "transactions.txt"
#define MAX_ATTEMPTS 3
#define DAILY_WITHDRAWAL_LIMIT 50000

typedef struct {
    int accountNumber;
    char name[50];
    char pin[5]; // 4-digit PIN
    double balance;
    int blocked;  // 0=active,1=blocked
} Customer;

typedef struct {
    int accountNumber;
    char type[15];  // Deposit, Withdraw, Transfer
    double amount;
    char date[25];
    int toAccount;  // for transfer
} Transaction;

// Function Prototypes
void createAccount();
int login();
void bankingMenu(int accNum);
void deposit(int accNum);
void withdraw(int accNum);
void transfer(int accNum);
void generateStatement(int accNum);
void miniStatement(int accNum);
void calculateInterest(int accNum);
void recordTransaction(Transaction t);
void viewAllCustomers();
void sortCustomersByBalance();
Customer getCustomerByAccount(int accNum);
void updateCustomer(Customer c);
void searchTransactionsByDate(int accNum);
void maskPIN(char *pin);
void adminPanel();

// ======= MAIN =======
int main() {
    int choice;
    while (1) {
        printf("\nWelcome to Secure Bank Management System\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar(); // consume newline

        switch(choice) {
            case 1: createAccount(); break;
            case 2: {
                int accNum = login();
                if (accNum != -1) bankingMenu(accNum);
                break;
            }
            case 3: exit(0);
            default: printf("Invalid Choice!\n");
        }
    }
    return 0;
}

// ======= CREATE ACCOUNT =======
void createAccount() {
    Customer c;
    FILE *fp = fopen(CUSTOMER_FILE, "ab");
    if (!fp) { printf("Error opening file!\n"); return; }

    printf("Enter Name: ");
    scanf(" %[^\n]s", c.name);

    printf("Enter 4-digit PIN: ");
    maskPIN(c.pin);

    c.balance = 0;
    c.blocked = 0;

    fseek(fp, 0, SEEK_END);
    c.accountNumber = ftell(fp)/sizeof(Customer) + 1001;

    fwrite(&c, sizeof(Customer), 1, fp);
    fclose(fp);

    printf("Account created successfully! Account Number: %d\n", c.accountNumber);
}

// ======= LOGIN =======
int login() {
    int accNum, attempts = 0;
    char pin[5];
    Customer c;

    printf("Enter Account Number: ");
    scanf("%d", &accNum);

    printf("Enter 4-digit PIN: ");
    maskPIN(pin);

    // Admin login
    if(accNum == 2609 && strcmp(pin,"1984") == 0) {
        printf("Admin Login Successful!\n");
        adminPanel();
        return -1; // admin doesn't go to normal banking
    }

    // Normal customer login
    c = getCustomerByAccount(accNum);
    if (c.accountNumber == 0) { printf("Account not found!\n"); return -1; }
    if (c.blocked) { printf("Account is blocked due to multiple wrong PIN attempts.\n"); return -1; }

    while (attempts < MAX_ATTEMPTS) {
        if (strcmp(pin, c.pin) == 0) {
            printf("Login successful!\n");
            return accNum;
        } else {
            attempts++;
            printf("Wrong PIN! Attempts left: %d\n", MAX_ATTEMPTS - attempts);
            if(attempts < MAX_ATTEMPTS) {
                printf("Enter 4-digit PIN: ");
                maskPIN(pin);
            }
        }
    }

    c.blocked = 1;
    updateCustomer(c);
    printf("Account blocked due to multiple failed attempts.\n");
    return -1;
}

// ======= BANKING MENU =======
void bankingMenu(int accNum) {
    int choice;
    while (1) {
        printf("\nBanking Menu\n");
        printf("1. Deposit\n2. Withdraw\n3. Fund Transfer\n4. Monthly Statement\n5. Mini Statement\n6. Interest Calculation\n7. Search Transactions By Date\n8. Logout\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: deposit(accNum); break;
            case 2: withdraw(accNum); break;
            case 3: transfer(accNum); break;
            case 4: generateStatement(accNum); break;
            case 5: miniStatement(accNum); break;
            case 6: calculateInterest(accNum); break;
            case 7: searchTransactionsByDate(accNum); break;
            case 8: return;
            default: printf("Invalid Choice!\n");
        }
    }
}

// ======= DEPOSIT =======
void deposit(int accNum) {
    Customer c = getCustomerByAccount(accNum);
    double amount;
    printf("Enter amount to deposit: ");
    scanf("%lf", &amount);
    if (amount <= 0) { printf("Invalid amount!\n"); return; }

    c.balance += amount;
    updateCustomer(c);

    Transaction t = {accNum, "Deposit", amount, "", 0};
    time_t now = time(NULL);
    strcpy(t.date, ctime(&now));
    t.date[strcspn(t.date, "\n")] = 0; // remove newline
    recordTransaction(t);

    printf("Deposit successful! New Balance: %.2lf\n", c.balance);
}

// ======= WITHDRAW =======
void withdraw(int accNum) {
    Customer c = getCustomerByAccount(accNum);
    double amount;
    printf("Enter amount to withdraw: ");
    scanf("%lf", &amount);

    if (amount <= 0 || amount > c.balance) { 
        printf("Invalid amount or insufficient balance!\n"); return; 
    }
    if (amount > DAILY_WITHDRAWAL_LIMIT) {
        printf("Daily withdrawal limit is %.2lf\n", (double)DAILY_WITHDRAWAL_LIMIT); return;
    }

    c.balance -= amount;
    updateCustomer(c);

    Transaction t = {accNum, "Withdraw", amount, "", 0};
    time_t now = time(NULL);
    strcpy(t.date, ctime(&now));
    t.date[strcspn(t.date, "\n")] = 0;
    recordTransaction(t);

    printf("Withdrawal successful! New Balance: %.2lf\n", c.balance);
}

// ======= FUND TRANSFER =======
void transfer(int accNum) {
    Customer from = getCustomerByAccount(accNum);
    int toAcc;
    double amount;

    printf("Enter recipient account number: ");
    scanf("%d", &toAcc);

    Customer to = getCustomerByAccount(toAcc);
    if (to.accountNumber == 0) { printf("Recipient account not found!\n"); return; }

    printf("Enter amount to transfer: ");
    scanf("%lf", &amount);
    if (amount <= 0 || amount > from.balance) { printf("Invalid amount!\n"); return; }

    from.balance -= amount;
    to.balance += amount;

    updateCustomer(from);
    updateCustomer(to);

    Transaction t1 = {accNum, "Transfer", amount, "", toAcc};
    Transaction t2 = {toAcc, "Transfer", amount, "", accNum};
    time_t now = time(NULL);
    strcpy(t1.date, ctime(&now));
    strcpy(t2.date, ctime(&now));
    t1.date[strcspn(t1.date, "\n")] = 0;
    t2.date[strcspn(t2.date, "\n")] = 0;

    recordTransaction(t1);
    recordTransaction(t2);

    printf("Transfer successful! New Balance: %.2lf\n", from.balance);
}

// ======= MONTHLY STATEMENT =======
void generateStatement(int accNum) {
    FILE *fp = fopen(TRANSACTION_FILE, "r");
    if (!fp) { printf("No transactions yet.\n"); return; }

    char line[150];
    printf("\nMonthly Statement for Account %d\n", accNum);
    printf("%-10s %-10s %-8s %-20s\n", "Type", "Amount", "ToAcc", "Date");

    while (fgets(line, sizeof(line), fp)) {
        int acc;
        sscanf(line, "%d", &acc);
        if (acc == accNum) {
            printf("%s", line+5);
        }
    }
    fclose(fp);
}

// ======= MINI STATEMENT =======
void miniStatement(int accNum) {
    FILE *fp = fopen(TRANSACTION_FILE, "r");
    if (!fp) { printf("No transactions yet.\n"); return; }

    char lines[100][150];
    int count = 0;
    char line[150];
    while (fgets(line, sizeof(line), fp)) {
        strcpy(lines[count++], line);
    }
    fclose(fp);

    printf("\nMini Statement (Last 5 transactions) for Account %d\n", accNum);
    printf("%-10s %-10s %-8s %-20s\n", "Type", "Amount", "ToAcc", "Date");

    int printed = 0;
    for (int i = count-1; i >=0 && printed <5; i--) {
        int acc;
        sscanf(lines[i], "%d", &acc);
        if (acc == accNum) {
            printf("%s", lines[i]+5);
            printed++;
        }
    }
}

// ======= INTEREST CALCULATION =======
void calculateInterest(int accNum) {
    Customer c = getCustomerByAccount(accNum);
    double interest = c.balance * 0.04; // 4% simple interest
    printf("Interest for this month: %.2lf\n", interest);
    c.balance += interest;
    updateCustomer(c);
    printf("Balance after interest: %.2lf\n", c.balance);
}

// ======= RECORD TRANSACTION =======
void recordTransaction(Transaction t) {
    FILE *fp = fopen(TRANSACTION_FILE, "a");
    if (!fp) return;
    fprintf(fp, "%d %-10s %-10.2lf %-8d %s\n", t.accountNumber, t.type, t.amount, t.toAccount, t.date);
    fclose(fp);
}

// ======= VIEW ALL CUSTOMERS =======
void viewAllCustomers() {
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    if (!fp) { printf("No customers found.\n"); return; }

    Customer c;
    printf("\nAccount\tName\tBalance\tBlocked\n");
    while (fread(&c, sizeof(Customer), 1, fp)) {
        if(c.accountNumber == 2609) continue; // hide admin
        printf("%d\t%s\t%.2lf\t%d\n", c.accountNumber, c.name, c.balance, c.blocked);
    }
    fclose(fp);
}

// ======= GET CUSTOMER BY ACCOUNT =======
Customer getCustomerByAccount(int accNum) {
    Customer c = {0};
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    if (!fp) return c;

    while (fread(&c, sizeof(Customer), 1, fp)) {
        if (c.accountNumber == accNum) {
            fclose(fp);
            return c;
        }
    }
    fclose(fp);
    c.accountNumber = 0;
    return c;
}

// ======= UPDATE CUSTOMER =======
void updateCustomer(Customer c) {
    FILE *fp = fopen(CUSTOMER_FILE, "rb+");
    if (!fp) return;

    Customer temp;
    while (fread(&temp, sizeof(Customer), 1, fp)) {
        if (temp.accountNumber == c.accountNumber) {
            fseek(fp, -sizeof(Customer), SEEK_CUR);
            fwrite(&c, sizeof(Customer), 1, fp);
            break;
        }
    }
    fclose(fp);
}

// ======= SEARCH TRANSACTIONS BY DATE =======
void searchTransactionsByDate(int accNum) {
    char dateStr[20];
    printf("Enter date keyword (e.g., Jan 28): ");
    scanf(" %[^\n]s", dateStr);

    FILE *fp = fopen(TRANSACTION_FILE, "r");
    if (!fp) { printf("No transactions yet.\n"); return; }

    char line[150];
    printf("\nTransactions on '%s' for Account %d\n", dateStr, accNum);
    printf("%-10s %-10s %-8s %-20s\n", "Type", "Amount", "ToAcc", "Date");

    while (fgets(line, sizeof(line), fp)) {
        int acc;
        sscanf(line, "%d", &acc);
        if (acc == accNum && strstr(line, dateStr)) {
            printf("%s", line+5);
        }
    }
    fclose(fp);
}

// ======= PIN MASKING =======
void maskPIN(char *pin) {
    scanf("%s", pin);
}

// ======= ADMIN PANEL =======
void adminPanel() {
    int choice;
    while(1) {
        printf("\nAdmin Panel\n");
        printf("1. View All Customers\n");
        printf("2. Sort Customers by Balance\n");
        printf("3. View All Transactions\n");
        printf("4. Exit Admin Panel\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        getchar();

        switch(choice) {
            case 1: viewAllCustomers(); break;
            case 2: sortCustomersByBalance(); break;
            case 3: {
                FILE *fp = fopen(TRANSACTION_FILE, "r");
                if(!fp){ printf("No transactions yet.\n"); break; }
                char line[150];
                printf("\nAll Transactions:\n");
                printf("%-10s %-10s %-8s %-20s\n", "Type","Amount","ToAcc","Date");
                while(fgets(line, sizeof(line), fp)) {
                    printf("%s", line+5);
                }
                fclose(fp);
                break;
            }
            case 4: return;
            default: printf("Invalid choice!\n");
        }
    }
}

// ======= SORT CUSTOMERS BY BALANCE =======
void sortCustomersByBalance() {
    FILE *fp = fopen(CUSTOMER_FILE, "rb");
    if(!fp){ printf("No customers found.\n"); return; }

    Customer customers[1000];
    int count=0;
    Customer c;
    while(fread(&c,sizeof(Customer),1,fp)){
        if(c.accountNumber!=2609) customers[count++] = c;
    }
    fclose(fp);

    // Bubble sort
    for(int i=0;i<count-1;i++){
        for(int j=0;j<count-i-1;j++){
            if(customers[j].balance < customers[j+1].balance){
                Customer temp = customers[j];
                customers[j]=customers[j+1];
                customers[j+1]=temp;
            }
        }
    }

    printf("\nCustomers sorted by balance:\n");
    printf("Account\tName\tBalance\n");
    for(int i=0;i<count;i++){
        printf("%d\t%s\t%.2lf\n", customers[i].accountNumber, customers[i].name, customers[i].balance);
    }
}
