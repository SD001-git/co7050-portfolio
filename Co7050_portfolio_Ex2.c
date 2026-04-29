#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define SMALL_BUF 32
#define BIG_INPUT 120
struct Config {
 char name[SMALL_BUF];
 int level;
 void (*apply)();
};
void normal_mode() {
 printf("\nConfig applied normally.\n");
}
void exploited_mode() {
 printf("\n*** EXPLOITED: CONTROL FLOW HIJACKED ***\n");
 exit(0);
}
void load_config_memcpy()
{
 struct Config cfg;
 char temp[BIG_INPUT];
 cfg.level = 1;
 cfg.apply = normal_mode;
 printf("\nEnter configuration text: ");
 fgets(temp, sizeof(temp), stdin); /* Vulnerability: */
 memcpy(cfg.name, temp, strlen(temp));
 printf("\n[DEBUG] name: %p", (void*)cfg.name);
 printf("\n[DEBUG] level: %p", (void*)&cfg.level);
 printf("\n[DEBUG] apply: %p\n", (void*)&cfg.apply);
 printf("\nStored Name: %s", cfg.name);
 printf("Level: %d\n", cfg.level);
 cfg.apply();
}
void load_config_scanf()
{
 struct Config cfg;
 cfg.level = 1;
 cfg.apply = normal_mode;
 printf("\nEnter device name (scanf): "); /* Vulnerability: */
 scanf("%s", cfg.name);
 printf("\nStored Name: %s\n", cfg.name);
 cfg.apply();
}
int main()
{
 printf("=== SMALL BUFFER OVERFLOW DEMO ===\n");
 printf("\n--- memcpy overflow test ---\n");
 load_config_memcpy();
 getchar(); // clear leftover newline
 printf("\n--- scanf overflow test ---\n");
 load_config_scanf();
 return 0;
}
