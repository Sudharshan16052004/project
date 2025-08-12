#include<stdio.h>
#include"BANK.h"
int main() {
    int choice;
    int logged_in_user = -1;

    srand(time(NULL)); // for account number generation
    load(); // load existing data from file

    while (1) {
        if (logged_in_user == -1) {
            display_main_menu();
            printf("Enter choice: ");
            scanf("%d", &choice);
            clear_input_buffer();

            switch (choice) {
                case 1:
                    if (register_member()) {
                        printf("Registration successful!\n");
                        save_to_file();
                    } else {
                        printf("Registration failed!\n");
                    }
                    break;
                case 2:
                    logged_in_user = login_user();
                    if (logged_in_user != -1) {
                        printf("Login successful!\n");
                    } else {
                        printf("Invalid username or password!\n");
                    }
                    break;
                case 3:
                    printf("Exiting program...\n");
                    save_to_file();
                    return 0;
                default:
                    printf("Invalid choice!\n");
            }
        } else {
            display_user_menu();
            printf("Enter choice: ");
            scanf("%d", &choice);
            clear_input_buffer();

            switch (choice) {
                case 1:
                    view_account_info(logged_in_user);
                    break;
                case 2:
                    deposit_money(logged_in_user);
                    save_to_file();
                    break;
                case 3:
                    withdraw_money(logged_in_user);
                    save_to_file();
                    break;
                case 4:
                    logged_in_user = -1;
                    printf("Logged out successfully!\n");
                    break;
                default:
                    printf("Invalid choice!\n");
            }
        }
    }
}
