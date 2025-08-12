#ifndef BANK_H
#define BANK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

// =============================
//        CONSTANTS
// =============================
#define MAX_MEMBERS 100
#define MAX_NAME 100
#define MAX_PASSWORD 30
#define MAX_USERNAME 30
#define MAX_EMAIL 50
#define MAX_PHONE 15

// =============================
//       STRUCT DEFINITION
// =============================
struct bank {
    char name[MAX_NAME];
    char dob[15];
    char gender;
    long long account_no;
    char email[MAX_EMAIL];
    char phone[MAX_PHONE];
    char user_name[MAX_USERNAME];
    char pass[MAX_PASSWORD];
    double balance;
    int atm_pin;
    int is_active;
};

// =============================
//    GLOBAL VARIABLES
// =============================
extern struct bank member[MAX_MEMBERS];
extern int total_members;

// =============================
//    FUNCTION PROTOTYPES
// =============================

// Menu display
void display_main_menu();
void display_user_menu();

// Core functions
int register_member();
int login_user();
void view_account_info(int index);
void deposit_money(int index);
void withdraw_money(int index);

// File handling
void save_to_file();
void load();

// Validation
int validate_email(char email[]);
int validate_phone(char phone[]);
int validate_password(char pass[]);
int find_user(char user_name[]);
long long account_number();
void clear_input_buffer();
void info_verify();

#endif // BANK_H
