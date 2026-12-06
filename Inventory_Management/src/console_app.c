#include "inventory.h"
#include <stdio.h>
#include <string.h>

static Inventory inv;
static int read_text(const char *prompt, char *s, int size) {
    int ch;
    char *end;
    printf("%s", prompt);
    if (!fgets(s, size, stdin)) return 0;
    end = strchr(s, '\n');
    if (end) { *end = '\0'; return 1; }
    while ((ch = getchar()) != '\n' && ch != EOF) { }
    return 0;
}
static int number(const char *prompt, int *n) {
    char text[64];
    return read_text(prompt, text, sizeof text) && inv_parse(text, n);
}
static void catalog(void) {
    int order[MAX_PRODUCTS], n = inv_sorted(&inv, order), i;
    for (i = 0; i < n; ++i) {
        Product *p = &inv.products[order[i]];
        printf("%d | %s | %d%s\n", p->id, p->name, p->quantity, p->quantity <= 5 ? " [LOW]" : "");
    }
}
int main(void) {
    int choice, id, qty, i, ok;
    char name[64];
    FILE *f;
    inv_init(&inv);
    f = fopen("inventory_console.txt", "r");
    if (f) {
        fclose(f);
        if (!inv_load(&inv, "inventory_console.txt")) { puts("Invalid data; original preserved."); return 1; }
    } else inv_seed(&inv);
    for (;;) {
        puts("\n1. Catalog  2. Search  3. Add  4. Stock in  5. Stock out  6. Undo  7. History  0. Save and exit");
        if (!number("Choice: ", &choice)) { if (feof(stdin)) break; puts("Invalid choice."); continue; }
        ok = 0;
        if (choice == 0) break;
        if (choice == 1) { catalog(); continue; }
        if (choice == 2) {
            if (number("ID: ", &id) && (i = inv_find(&inv, id)) != 0) printf("%s: %d units\n", inv.products[i].name, inv.products[i].quantity);
            else puts("Not found.");
            continue;
        }
        if (choice == 3) ok = number("ID: ", &id) && read_text("Name: ", name, sizeof name) && number("Stock: ", &qty) && inv_add(&inv, id, name, qty);
        else if (choice == 4 || choice == 5) ok = number("ID: ", &id) && number("Amount: ", &qty) && qty > 0 && inv_update(&inv, id, choice == 4 ? qty : -qty);
        else if (choice == 6) ok = inv_undo(&inv);
        else if (choice == 7) {
            for (i = inv.top - 1; i >= 0; --i) printf("#%d: %d -> %d\n", inv.history[i].id, inv.history[i].before, inv.history[i].after);
            continue;
        }
        puts(ok ? "Success." : "Operation rejected.");
        if (ok && !inv_save(&inv, "inventory_console.txt")) puts("Save failed; retry on exit.");
    }
    if (!inv_save(&inv, "inventory_console.txt")) { puts("Save failed."); return 1; }
    return 0;
}
