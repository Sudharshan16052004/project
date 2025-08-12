#include "bank.h"

// =============================
//   GLOBAL VARIABLE DEFINITIONS
// =============================
struct bank member[MAX_MEMBERS];
int total_members = 0;

// =============================
//       MENU FUNCTIONS
// =============================
void display_main_menu() {
    printf("\n========================================");
    printf("\n1. REGISTER NEW MEMBER");
    printf("\n2. LOGIN");
    printf("\n3. EXIT");
    printf("\n========================================\n");
}

void display_user_menu() {
    printf("\n--- USER MENU ---");
    printf("\n1. View Account Info");
    printf("\n2. Deposit Money");
    printf("\n3. Withdraw Money");
    printf("\n4. Logout");
    printf("\n------------------\n");
}

// =============================
//     VALIDATION FUNCTIONS
// =============================
int validate_email(char email[]) {
    return strchr(email, '@') != NULL && strchr(email, '.') != NULL;
}

int validate_phone(char phone[]) {
    int len = strlen(phone);
    if (len != 10) return 0;
    for (int i = 0; i < len; i++) {
        if (!isdigit(phone[i])) return 0;
    }
    return 1;
}

int validate_password(char pass[]) {
    return strlen(pass) >= 6;
}

// =============================
//     FILE HANDLING FUNCTIONS
// =============================
void save_to_file() {
    FILE *fp = fopen("bankdata.dat", "wb");
    if (fp == NULL) {
        printf("Error saving data!\n");
        return;
    }
    fwrite(&total_members, sizeof(int), 1, fp);
    fwrite(member, sizeof(struct bank), total_members, fp);
    fclose(fp);
}

void load() {
    FILE *fp = fopen("bankdata.dat", "rb");
    if (fp == NULL) {
        total_members = 0;
        return;
    }
    fread(&total_members, sizeof(int), 1, fp);
    fread(member, sizeof(struct bank), total_members, fp);
    fclose(fp);
}

// =============================
//      ACCOUNT FUNCTIONS
// =============================
long long account_number() {
    return 1000000000LL + rand() % 9000000000LL;
}

int find_user(char user_name[]) {
    for (int i = 0; i < total_members; i++) {
        if (strcmp(member[i].user_name, user_name) == 0) {
            return i;
        }
    }
    return -1;
}

int register_member() {
    if (total_members >= MAX_MEMBERS) {
        printf("Cannot register more members.\n");
        return 0;
    }

    struct bank new_member;
    printf("Enter Name: ");
    fgets(new_member.name, MAX_NAME, stdin);
    new_member.name[strcspn(new_member.name, "\n")] = 0;

    printf("Enter DOB (dd/mm/yyyy): ");
    fgets(new_member.dob, sizeof(new_member.dob), stdin);
    new_member.dob[strcspn(new_member.dob, "\n")] = 0;

    printf("Enter Gender (M/F): ");
    scanf(" %c", &new_member.gender);
    clear_input_buffer();

    printf("Enter Email: ");
    fgets(new_member.email, MAX_EMAIL, stdin);
    new_member.email[strcspn(new_member.email, "\n")] = 0;
    if (!validate_email(new_member.email)) {
        printf("Invalid Email!\n");
        return 0;
    }

    printf("Enter Phone: ");
    fgets(new_member.phone, MAX_PHONE, stdin);
    new_member.phone[strcspn(new_member.phone, "\n")] = 0;
    if (!validate_phone(new_member.phone)) {
        printf("Invalid Phone!\n");
        return 0;
    }

    printf("Choose Username: ");
    fgets(new_member.user_name, MAX_USERNAME, stdin);
    new_member.user_name[strcspn(new_member.user_name, "\n")] = 0;
    if (find_user(new_member.user_name) != -1) {
        printf("Username already exists!\n");
        return 0;
    }

    printf("Choose Password: ");
    fgets(new_member.pass, MAX_PASSWORD, stdin);
    new_member.pass[strcspn(new_member.pass, "\n")] = 0;
    if (!validate_password(new_member.pass)) {
        printf("Password too short!\n");
        return 0;
    }

    printf("Set ATM PIN (4 digits): ");
    scanf("%d", &new_member.atm_pin);
    clear_input_buffer();

    new_member.account_no = account_number();
    new_member.balance = 0.0;
    new_member.is_active = 1;

    member[total_members++] = new_member;
    return 1;
}

int login_user() {
    char username[MAX_USERNAME], password[MAX_PASSWORD];
    printf("Username: ");
    fgets(username, MAX_USERNAME, stdin);
    username[strcspn(username, "\n")] = 0;

    printf("Password: ");
    fgets(password, MAX_PASSWORD, stdin);
    password[strcspn(password, "\n")] = 0;

    int index = find_user(username);
    if (index != -1 && strcmp(member[index].pass, password) == 0) {
        return index;
    }
    return -1;
}

void view_account_info(int index) {
    printf("\n--- ACCOUNT INFO ---\n");
    printf("Name: %s\n", member[index].name);
    printf("DOB: %s\n", member[index].dob);
    printf("Gender: %c\n", member[index].gender);
    printf("Account No: %lld\n", member[index].account_no);
    printf("Email: %s\n", member[index].email);
    printf("Phone: %s\n", member[index].phone);
    printf("Balance: %.2f\n", member[index].balance);
}

void deposit_money(int index) {
    double amount;
    printf("Enter amount to deposit: ");
    scanf("%lf", &amount);
    clear_input_buffer();
    if (amount > 0) {
        member[index].balance += amount;
        printf("Deposited %.2f successfully!\n", amount);
    } else {
        printf("Invalid amount!\n");
    }
}

void withdraw_money(int index) {
    double amount;
    printf("Enter amount to withdraw: ");
    scanf("%lf", &amount);
    clear_input_buffer();
    if (amount > 0 && amount <= member[index].balance) {
        member[index].balance -= amount;
        printf("Withdrawn %.2f successfully!\n", amount);
    } else {
        printf("Invalid or insufficient funds!\n");
    }
}

// =============================
//     HELPER FUNCTIONS
// =============================
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void info_verify() {
    // Placeholder if needed later
}
