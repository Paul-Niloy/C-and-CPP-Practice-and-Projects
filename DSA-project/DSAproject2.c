#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#define MAX_NAME 50
#define MAX_PHONE 20
#define MAX_ADDR 150
#define MAX_DATE 15
#define DATA_FILE "users.txt"
#define PASS_FILE "password.txt"

// ====== Clear Screen Helper ======
void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// ====== gotoxy Helper (Windows cursor positioning) ======
void gotoxy(int x, int y) {
    COORD coord;
    coord.X = (SHORT)x;
    coord.Y = (SHORT)y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// ====== Pause Helper ======
void pause_screen() {
    printf("\n\nPress Enter to return to the menu...");
    getchar();
}

// ====== Structures ======
typedef struct Deposit {
    double amount;
    char date[MAX_DATE];
    struct Deposit *next;
} Deposit;

typedef struct LoanRecord {
    char type[8];          // "GIVE" or "RETURN"
    double amount;
    char date[MAX_DATE];
    struct LoanRecord *next;
} LoanRecord;

typedef struct User {
    int id;
    char name[MAX_NAME];
    char phone[MAX_PHONE];
    char address[MAX_ADDR];
    char reg_date[MAX_DATE];  // registration date
    double loan;              // total owed (principal)
    double balance;
    Deposit *deposits;        // linked list of deposits
    LoanRecord *loans;        // linked list of loan history
    struct User *left;
    struct User *right;
} User;

User *root = NULL;
int next_id = 1;

// ====== Password Functions ======
void load_password(char *pass) {
    FILE *fp = fopen(PASS_FILE, "r");
    if(!fp) { strcpy(pass, "dsalab"); return; } // default
    if(fgets(pass, 50, fp)) pass[strcspn(pass, "\n")] = 0;
    fclose(fp);
}

int check_password() {
    char correct_pass[50];
    load_password(correct_pass);

    char input[50];
    int attempts = 3;

    while(attempts--) {
        printf("Enter system password: ");
        if(!fgets(input, sizeof(input), stdin)) return 0;
        input[strcspn(input, "\n")] = 0;

        if(strcmp(input, correct_pass) == 0) {
            printf("Access granted!\n\n");
            return 1;
        } else {
            printf("Incorrect password. ");
            if(attempts > 0)
                printf("Try again (%d attempts left).\n", attempts);
            else
                printf("No attempts left. Exiting.\n");
        }
    }
    return 0;
}

void update_password() {
    char current[50], new_pass[50], confirm[50], correct_pass[50];
    load_password(correct_pass);

    printf("Enter current password: ");
    if(!fgets(current, sizeof(current), stdin)) return;
    current[strcspn(current, "\n")] = 0;

    if(strcmp(current, correct_pass) != 0) {
        printf("Incorrect current password.\n");
        return;
    }

    printf("Enter new password: ");
    if(!fgets(new_pass, sizeof(new_pass), stdin)) return;
    new_pass[strcspn(new_pass, "\n")] = 0;

    printf("Confirm new password: ");
    if(!fgets(confirm, sizeof(confirm), stdin)) return;
    confirm[strcspn(confirm, "\n")] = 0;

    if(strcmp(new_pass, confirm) != 0) {
        printf("Passwords do not match. Password not changed.\n");
        return;
    }

    FILE *fp = fopen(PASS_FILE, "w");
    if(fp) {
        fprintf(fp, "%s\n", new_pass);
        fclose(fp);
    }
    printf("Password updated successfully!\n");
}

// ====== Deposit helpers ======
Deposit* create_deposit(double amount, const char *date) {
    Deposit *d = (Deposit*)malloc(sizeof(Deposit));
    d->amount = amount;
    strncpy(d->date, date, MAX_DATE-1);
    d->date[MAX_DATE-1] = '\0';
    d->next = NULL;
    return d;
}

void append_deposit(User *u, double amount, const char *date) {
    Deposit *d = create_deposit(amount, date);
    if(!u->deposits) u->deposits = d;
    else {
        Deposit *p = u->deposits;
        while(p->next) p = p->next;
        p->next = d;
    }
}

void free_deposits(Deposit *d) {
    while(d) {
        Deposit *t = d->next;
        free(d);
        d = t;
    }
}

// ====== Loan helpers ======
LoanRecord* create_loan(const char *type, double amount, const char *date) {
    LoanRecord *l = (LoanRecord*)malloc(sizeof(LoanRecord));
    strncpy(l->type, type, sizeof(l->type)-1); l->type[sizeof(l->type)-1] = '\0';
    l->amount = amount;
    strncpy(l->date, date, MAX_DATE-1); l->date[MAX_DATE-1]='\0';
    l->next = NULL;
    return l;
}

void append_loan(User *u, const char *type, double amount, const char *date) {
    LoanRecord *l = create_loan(type, amount, date);
    if(!u->loans) u->loans = l;
    else {
        LoanRecord *p = u->loans;
        while(p->next) p = p->next;
        p->next = l;
    }
}

void free_loans(LoanRecord *l) {
    while(l) {
        LoanRecord *t = l->next;
        free(l);
        l = t;
    }
}

// ====== BST Functions ======
User* insert(User *node, User *new_user) {
    if(node == NULL) return new_user;
    if(new_user->id < node->id)
        node->left = insert(node->left, new_user);
    else
        node->right = insert(node->right, new_user);
    return node;
}

User* search(User *node, int id) {
    if(node == NULL || node->id == id) return node;
    if(id < node->id) return search(node->left, id);
    else return search(node->right, id);
}

User* find_min(User *node) {
    while(node && node->left) node = node->left;
    return node;
}

User* delete_user(User *node, int id) {
    if(node == NULL) return NULL;
    if(id < node->id) node->left = delete_user(node->left, id);
    else if(id > node->id) node->right = delete_user(node->right, id);
    else {
        if(node->left == NULL) {
            User *r = node->right;
            free_deposits(node->deposits);
            free_loans(node->loans);
            free(node);
            return r;
        } else if(node->right == NULL) {
            User *l = node->left;
            free_deposits(node->deposits);
            free_loans(node->loans);
            free(node);
            return l;
        } else {
            User *min = find_min(node->right);
            node->id = min->id;
            strcpy(node->name, min->name);
            strcpy(node->phone, min->phone);
            strcpy(node->address, min->address);
            strcpy(node->reg_date, min->reg_date);
            node->loan = min->loan;
            node->balance = min->balance;
            free_deposits(node->deposits); node->deposits = NULL;
            free_loans(node->loans); node->loans = NULL;
            Deposit *dp = min->deposits;
            while(dp) { append_deposit(node, dp->amount, dp->date); dp = dp->next; }
            LoanRecord *lp = min->loans;
            while(lp) { append_loan(node, lp->type, lp->amount, lp->date); lp = lp->next; }
            node->right = delete_user(node->right, min->id);
        }
    }
    return node;
}

// ====== File Management ======
void save_to_file(User *node, FILE *fp) {
    if(!node) return;
    save_to_file(node->left, fp);

    fprintf(fp, "%d|%s|%s|%s|%s|%.2f|%.2f|",
            node->id, node->name, node->phone, node->address, node->reg_date, node->loan, node->balance);

    int dcount = 0;
    Deposit *d = node->deposits;
    while(d) { dcount++; d = d->next; }
    fprintf(fp, "%d|", dcount);
    if(dcount == 0) {
        fprintf(fp, "-|"); // placeholder for empty deposit list
    } else {
        d = node->deposits;
        for(int i=0; d; i++, d = d->next) {
            fprintf(fp, "%.2f@%s", d->amount, d->date);
            if(d->next) fprintf(fp, ",");
        }
        fprintf(fp, "|");
    }

    int lcount = 0;
    LoanRecord *l = node->loans;
    while(l) { lcount++; l = l->next; }
    fprintf(fp, "%d|", lcount);
    if(lcount == 0) {
        fprintf(fp, "-"); // placeholder for empty loan list
    } else {
        l = node->loans;
        for(int i=0; l; i++, l = l->next) {
            fprintf(fp, "%s@%.2f@%s", l->type, l->amount, l->date);
            if(l->next) fprintf(fp, ",");
        }
    }

    fprintf(fp, "\n");
    save_to_file(node->right, fp);
}

void write_file() {
    FILE *fp = fopen(DATA_FILE, "w");
    if(!fp) { printf("Error opening file for writing.\n"); return; }
    save_to_file(root, fp);
    fclose(fp);
}

void load_file() {
    FILE *fp = fopen(DATA_FILE, "r");
    if(!fp) return;

    char line[4096];
    while(fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\n")] = 0;

        char *tok = strtok(line, "|");
        if(!tok) continue;
        int id = atoi(tok);

        tok = strtok(NULL, "|"); if(!tok) continue; char name[MAX_NAME]; strcpy(name, tok);
        tok = strtok(NULL, "|"); if(!tok) continue; char phone[MAX_PHONE]; strcpy(phone, tok);
        tok = strtok(NULL, "|"); if(!tok) continue; char address[MAX_ADDR]; strcpy(address, tok);
        tok = strtok(NULL, "|"); if(!tok) continue; char reg_date[MAX_DATE]; strcpy(reg_date, tok);
        tok = strtok(NULL, "|"); if(!tok) continue; double loan = atof(tok);
        tok = strtok(NULL, "|"); if(!tok) continue; double balance = atof(tok);

        tok = strtok(NULL, "|"); if(!tok) continue; int dep_count = atoi(tok);
        char deposit_list[2048] = "";
        tok = strtok(NULL, "|");
        if(tok) strncpy(deposit_list, tok, sizeof(deposit_list)-1);

        tok = strtok(NULL, "|"); if(!tok) continue; int loan_count = atoi(tok);
        char loan_list[2048] = "";
        tok = strtok(NULL, "|");
        if(tok) strncpy(loan_list, tok, sizeof(loan_list)-1);

        User *u = (User*)malloc(sizeof(User));
        u->id = id;
        strncpy(u->name, name, MAX_NAME-1); u->name[MAX_NAME-1] = '\0';
        strncpy(u->phone, phone, MAX_PHONE-1); u->phone[MAX_PHONE-1] = '\0';
        strncpy(u->address, address, MAX_ADDR-1); u->address[MAX_ADDR-1] = '\0';
        strncpy(u->reg_date, reg_date, MAX_DATE-1); u->reg_date[MAX_DATE-1] = '\0';
        u->loan = loan;
        u->balance = balance;
        u->deposits = NULL;
        u->loans = NULL;
        u->left = u->right = NULL;

        if(u->id >= next_id) next_id = u->id + 1;

        // If deposit_list equals "-" or dep_count == 0, treat as empty
        if(dep_count > 0 && deposit_list[0] != '\0' && !(dep_count==0 && deposit_list[0]=='-')) {
            if(!(deposit_list[0]=='-' && dep_count==0)) {
                char *entry = strtok(deposit_list, ",");
                while(entry) {
                    char *at = strchr(entry, '@');
                    if(at) {
                        *at = '\0';
                        double amt = atof(entry);
                        char *dstr = at + 1;
                        append_deposit(u, amt, dstr);
                    }
                    entry = strtok(NULL, ",");
                }
            }
        } else if (dep_count > 0 && deposit_list[0] == '-') {
            // nothing to do (inconsistent, but avoid crash)
        } else if (dep_count==0) {
            // nothing to do
        }

        // loans
        if(loan_count > 0 && loan_list[0] != '\0' && !(loan_count==0 && loan_list[0]=='-')) {
            if(!(loan_list[0]=='-' && loan_count==0)) {
                char *entry = strtok(loan_list, ",");
                while(entry) {
                    char *first = strchr(entry, '@');
                    if(first) {
                        *first = '\0';
                        char typebuf[8]; strcpy(typebuf, entry);
                        char *second = strchr(first + 1, '@');
                        if(second) {
                            *second = '\0';
                            double amt = atof(first + 1);
                            char *dstr = second + 1;
                            append_loan(u, typebuf, amt, dstr);
                        }
                    }
                    entry = strtok(NULL, ",");
                }
            }
        } else if (loan_count > 0 && loan_list[0] == '-') {
            // nothing to do
        } else if (loan_count==0) {
            // nothing to do
        }

        root = insert(root, u);
    }

    fclose(fp);
}

// ====== User Functions ======
User* create_user() {
    User *u = (User*)malloc(sizeof(User));
    u->id = next_id++;
    printf("Our new User's ID is: %d\n", u->id);

    printf("Enter name: ");
    fgets(u->name, MAX_NAME, stdin);
    u->name[strcspn(u->name, "\n")] = 0;

    printf("Enter phone: ");
    fgets(u->phone, MAX_PHONE, stdin);
    u->phone[strcspn(u->phone, "\n")] = 0;

    printf("Enter address: ");
    fgets(u->address, MAX_ADDR, stdin);
    u->address[strcspn(u->address, "\n")] = 0;

    printf("Enter registration date (DD-MM-YYYY): ");
    fgets(u->reg_date, MAX_DATE, stdin);
    u->reg_date[strcspn(u->reg_date, "\n")] = 0;

    u->loan = 0;
    u->balance = 0;
    u->deposits = NULL;
    u->loans = NULL;
    u->left = u->right = NULL;

    return u;
}

void show_user(User *u) {
    if(!u) return;
    printf("ID: %d\nName: %s\nPhone: %s\nAddress: %s\nRegistration Date: %s\nLoan: %.2f BDT\nLoan + 20%% Interest: %.2f BDT\nBalance: %.2f BDT\n",
           u->id, u->name, u->phone, u->address, u->reg_date, u->loan, u->loan*1.20, u->balance);

    printf("\nDeposit History:\n");
    if(!u->deposits) {
        printf("  No deposits yet.\n");
    } else {
        int i = 1;
        Deposit *p = u->deposits;
        while(p) {
            printf("  %2d. %10.2f BDT   %s\n", i, p->amount, p->date);
            p = p->next; i++;
        }
    }

    printf("\nLoan History:\n");
    printf("%-12s %-12s %-12s\n", "Type", "Amount", "Date");
    printf("--------------------------------\n");
    if(!u->loans) {
        printf("No loan history.\n");
    } else {
        LoanRecord *q = u->loans;
        while(q) {
            printf("%-12s %10.2f   %-12s\n", q->type, q->amount, q->date);
            q = q->next;
        }
    }
    printf("\n");
}

void inorder_print(User *n) {
    if(!n) return;
    inorder_print(n->left);
    printf("%-4d %-20s %-15s %-25s %10.2f BDT %10.2f BDT\n",
           n->id, n->name, n->phone, n->address, n->loan, n->balance);
    inorder_print(n->right);
}

void show_all(User *node) {
    if(!node) {
        printf("No users to display.\n");
        return;
    }
    printf("%-4s %-20s %-15s %-25s %14s %14s\n",
           "ID", "Name", "Phone", "Address", "Loan", "Balance");
    printf("-----------------------------------------------------------------------\n");
    inorder_print(node);
}

// ====== Update Function ======
void update_user(User *u) {
    char tmp[MAX_ADDR];
    printf("Leave blank to keep current.\n");

    printf("Current name: %s\nNew name: ", u->name);
    fgets(tmp, MAX_NAME, stdin); tmp[strcspn(tmp, "\n")]=0;
    if(strlen(tmp)) strcpy(u->name, tmp);

    printf("Current phone: %s\nNew phone: ", u->phone);
    fgets(tmp, MAX_PHONE, stdin); tmp[strcspn(tmp, "\n")]=0;
    if(strlen(tmp)) strcpy(u->phone, tmp);

    printf("Current address: %s\nNew address: ", u->address);
    fgets(tmp, MAX_ADDR, stdin); tmp[strcspn(tmp, "\n")]=0;
    if(strlen(tmp)) strcpy(u->address, tmp);

    printf("Current registration date: %s\nNew registration date (DD-MM-YYYY): ", u->reg_date);
    fgets(tmp, MAX_DATE, stdin); tmp[strcspn(tmp, "\n")]=0;
    if(strlen(tmp)) strcpy(u->reg_date, tmp);

    printf("User updated successfully!\n");
    write_file();
}

// ====== Loan and Deposit ======
void loan_section(User *u) {
    int choice;
    double amt;
    char date[MAX_DATE];

    printf("1. Give Loan  2. Return Loan\nChoose: ");
    if(scanf("%d",&choice)!=1){ while(getchar()!='\n'); return; }
    getchar();

    if(choice==1) { // GIVE LOAN
        if(u->loan > 0) {
            printf("This person already have an unpaid loan. He/She cannot take a new loan.\n");
            return;
        }

        printf("Enter loan amount: ");
        if(scanf("%lf",&amt)!=1){ while(getchar()!='\n'); return; }
        getchar();

        if(amt <= 0){
            printf("Invalid amount.\n");
            return;
        }

        printf("Enter loan date (DD-MM-YYYY): ");
        if(!fgets(date, sizeof(date), stdin)) return;
        date[strcspn(date, "\n")] = 0;

        u->loan += amt;
        append_loan(u, "GIVE", amt, date);

        printf("Loan given successfully! Total owed: %.2f BDT\n", u->loan);
    }

    else if(choice==2) {
        if(u->loan <= 0){ printf("No loan to return.\n"); return;}
        double totalWithInterest = u->loan * 1.20;
        printf("Total loan with 20%% interest: %.2f BDT\n", totalWithInterest);

        printf("Enter return amount: ");
        if(scanf("%lf",&amt)!=1){ while(getchar()!='\n'); return; }
        getchar();
        if(amt < totalWithInterest){
            printf("He/She must pay full amount with 20%% interest.\n");
            return;
        }

        printf("Enter return date (DD-MM-YYYY): ");
        if(!fgets(date, sizeof(date), stdin)) return;
        date[strcspn(date, "\n")] = 0;

        append_loan(u, "RETURN", amt, date);
        u->loan = 0;
        printf("Loan cleared successfully! Paid %.2f BDT (including 20%% interest)\n", amt);
    } else printf("Invalid choice.\n");

    write_file();
}

void deposit_money(User *u) {
    double amt;
    char date[MAX_DATE];
    printf("Enter deposit amount: ");
    if(scanf("%lf",&amt)!=1){ while(getchar()!='\n'); return; }
    getchar();
    if(amt<=0){ printf("Invalid amount.\n"); return;}
    printf("Enter deposit date (DD-MM-YYYY): ");
    if(!fgets(date, sizeof(date), stdin)) return;
    date[strcspn(date, "\n")] = 0;

    u->balance += amt;
    append_deposit(u, amt, date);
    printf("Deposited %.2f BDT. New balance: %.2f BDT\n", amt, u->balance);
    write_file();
}

// ====== Individual Profile ======
void view_individual_profile() {
    int id;
    printf("Enter User ID to view profile: ");
    if(scanf("%d", &id)!=1){ while(getchar()!='\n'); return; }
    getchar();
    User *u = search(root, id);
    if(u) show_user(u);
    else printf("User not found.\n");
}

// ====== Save & Exit ======
void save_and_exit() {
    write_file();   // save all data to file
    clear_screen();
    printf("\nAll data has been saved successfully!\n");
    printf("Exiting the program...\n");
    exit(0);        // terminate program
}

// ====== Main Menu ======
int main() {
    if(!check_password()) return 0;
    load_file();

    int choice;
    while(1) {
        clear_screen();  // clear console before showing menu

        // Dual-column menu (Option A)
        gotoxy(30,7);
        printf("1. Add");
        gotoxy(30,8);
        printf("2. Delete");
        gotoxy(30,9);
        printf("3. Update");
        gotoxy(30,10);
        printf("4. ShowAll");

        gotoxy(70,7);
        printf("5. View Profile");
        gotoxy(70,8);
        printf("6. Loan");
        gotoxy(70,9);
        printf("7. Deposit");
        gotoxy(70,10);
        printf("8. Change Password");

        gotoxy(50,12);
        printf("9. Save & Exit");

        gotoxy(50,14);
        printf("Choose: ");
        if(scanf("%d",&choice)!=1){ while(getchar()!='\n'); printf("Invalid input.\n"); pause_screen(); continue; }
        getchar();

        if(choice==1){
            User* u = create_user();
            root = insert(root,u);
            write_file();
            printf("\nNew user added successfully!\n");
            pause_screen();

        } else if(choice==2){
            int id;
            printf("Enter ID to delete: ");
            if(scanf("%d",&id)!=1){ while(getchar()!='\n'); continue; }
            getchar();
            User* u = search(root, id);
            if(u){
                if(u->loan > 0){
                    printf("Cannot delete this account. The user must settle their loan before deletion.\n");
                } else {
                    root = delete_user(root,id);
                    write_file();
                    printf("Account deleted successfully.\n");
                }
            } else {
                printf("User not found.\n");
            }
            pause_screen();

        } else if(choice==3){
            int id;
            printf("Enter ID to update: ");
            if(scanf("%d",&id)!=1){ while(getchar()!='\n'); continue; }
            getchar();
            User* u = search(root,id);
            if(u) update_user(u);
            else printf("User not found.\n");
            pause_screen();

        } else if(choice==4){
            show_all(root);
            pause_screen();

        } else if(choice==5){
            view_individual_profile();
            pause_screen();

        } else if(choice==6){
            int id;
            printf("Enter ID for loan operations: ");
            if(scanf("%d",&id)!=1){ while(getchar()!='\n'); continue; }
            getchar();
            User* u = search(root,id);
            if(u) loan_section(u);
            else printf("User not found.\n");
            pause_screen();

        } else if(choice==7){
            int id;
            printf("Enter ID for deposit: ");
            if(scanf("%d",&id)!=1){ while(getchar()!='\n'); continue; }
            getchar();
            User* u = search(root,id);
            if(u) deposit_money(u);
            else printf("User not found.\n");
            pause_screen();

        } else if(choice==8){
            update_password();
            pause_screen();

        } else if(choice==9){
            // Only exit option: always save before exit
            save_and_exit();

        } else {
            printf("Invalid choice.\n");
            pause_screen();
        }
    }

    return 0;
}
