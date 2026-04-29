#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SMALL_BUF 32
#define LARGE_INPUT 256
void admin_access();
void user_login();
void show_menu();
int main()
{
 printf("=== CONTROL FLOW INTEGRITY DEMO ===\n");
 show_menu();
 return 0;
}
void show_menu()
{
 char option[8];
 while (1)
 {
 printf("\n--- Menu ---\n");
 printf("1. User Login\n");
 printf("2. Exit\n");
 printf("Select option: ");
 fgets(option, sizeof(option), stdin);
 switch (atoi(option))
 {
 case 1:
 user_login();
 break;
 case 2:
 printf("Goodbye!\n");
 exit(0);
 default:
 printf("Invalid selection.\n");
 }
 }
}
void user_login()
{
 char username[SMALL_BUF];
 char temp_input[LARGE_INPUT];
 int privilege = 1;
void (*access_control)() = user_login;
 printf("\nEnter username: ");
 fgets(temp_input, sizeof(temp_input), stdin);// Vulnerable copy
 strcpy(username, temp_input);
 printf("\n[DEBUG] username buffer at: %p", (void*)username);
 printf("\n[DEBUG] privilege variable at: %p", (void*)&privilege);
 printf("\n[DEBUG] function pointer at: %p\n",
(void*)&access_control);
 printf("Welcome, %s", username);
 printf("Your privilege level is %d\n", privilege);
 // Check privilege corruption
 if (privilege > 50)
 {
 printf("[WARNING] Unexpected privilege level detected!\n");
 } // **Call via function pointer**
 access_control();
}
void admin_access()
{
 printf("\n*************************************\n");
 printf("** ILLEGAL ADMIN ACCESS ACHIEVED **\n");
 printf("** CONTROL FLOW INTEGRITY BROKEN **\n");
 printf("*************************************\n");
 exit(0);
}