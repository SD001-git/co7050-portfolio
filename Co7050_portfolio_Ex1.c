#include "Co7050_portfolio_Ex1.h"
void show_menu( )
{
 printf("\n============================\n");
 printf(" System Admin Toolkit v1.0\n");
 printf("============================\n");
 printf("1. List a directory\n");
 printf("2. Search in files\n");
 printf("3. Run custom system command\n");
 printf("4. Exit \n");
 printf("Choose an option: ");
}
void list_directory()
{
 char path[16]; // SMALL buffer
 int is_admin = 0; // ADJACENT control variable
 char command[64]; // Larger buffer (safe target)
 printf("Enter directory path: "); // INTENTIONALLY UNSAFE forstack overflow lab
 gets(path);
 if (is_admin == 1)
 {
 printf("[+] Admin mode enabled\n");
 }
 sprintf(command, "ls -l %s", path);
 printf("\n[EXECUTING]: %s\n", command);
}
void search_in_files()
{
 char keyword[16];
 char location[16];
 int authorised = 0; // Adjacent variable
 printf("Search keyword: ");
 gets(keyword); // UNSAFE
 printf("Search in directory: ");
 gets(location); // UNSAFE
 if (authorised)
 {
 printf("[+] Authorised search\n");
 }
 printf("Searching for %s in %s\n", keyword, location);
}
void run_custom_command()
{
 char cmd[32]; // Small buffer
 printf("Enter any system command: ");
 gets(cmd); // UNSAFE
 printf("Command received: %s\n", cmd);
}
int main()
{
 char buffer[4]; // VERY small buffer
 int choice = 0;
 while (1)
 {
 show_menu();
 gets(buffer); // UNSAFE
 choice = atoi(buffer);
 switch (choice)
 {
 case 1: list_directory(); break;
 case 2: search_in_files(); break;
 case 3: run_custom_command(); break;
 case 4: exit(0);
 default: printf("Invalid option.\n");
 }
 }
 return 0;
}