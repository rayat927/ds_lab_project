#include "inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#ifdef _WIN32
#include <windows.h>
#endif

void inv_init(Inventory *inv) {
    memset(inv, 0, sizeof *inv);
}

static int hash(int id) {
    return id % HASH_SIZE;
}

int inv_find(const Inventory *inv, int id) {
    int i;
    if (id <= 0) return 0;
    i = inv->buckets[hash(id)];
    while (i != 0) {
        if (inv->products[i].id == id) return i;
        i = inv->products[i].next;
    }
    return 0;
}

int inv_add(Inventory *inv, int id, const char *name, int quantity) {
    int i, b, *link;
    if (id <= 0 || !name || !name[0] || strlen(name) >= NAME_SIZE) return 0;
    if (strchr(name, '|') || strchr(name, '\n') || strchr(name, '\r')) return 0;
    if (quantity < 0 || quantity > MAX_STOCK || inv->count == MAX_PRODUCTS) return 0;
    if (inv_find(inv, id)) return 0;
    i = ++inv->count;
    inv->products[i].id = id;
    strcpy(inv->products[i].name, name);
    inv->products[i].quantity = quantity;
    b = hash(id);
    inv->products[i].next = inv->buckets[b];
    inv->buckets[b] = i;
    link = &inv->root;
    while (*link != 0) {
        Product *p = &inv->products[*link];
        link = id < p->id ? &p->left : &p->right;
    }
    *link = i;
    return 1;
}

int inv_update(Inventory *inv, int id, int delta) {
    int i = inv_find(inv, id), old;
    if (!i || !delta || inv->top == MAX_HISTORY) return 0;
    old = inv->products[i].quantity;
    if (delta < -old || delta > MAX_STOCK - old) return 0;
    inv->history[inv->top].id = id;
    inv->history[inv->top].before = old;
    inv->history[inv->top].after = old + delta;
    ++inv->top;
    inv->products[i].quantity = old + delta;
    return 1;
}

int inv_undo(Inventory *inv) {
    Change c;
    int i;
    if (inv->top == 0) return 0;
    c = inv->history[--inv->top];
    i = inv_find(inv, c.id);
    inv->products[i].quantity = c.before;
    return 1;
}

static void inorder(const Inventory *inv, int i, int *out, int *n) {
    if (!i) return;
    inorder(inv, inv->products[i].left, out, n);
    out[(*n)++] = i;
    inorder(inv, inv->products[i].right, out, n);
}

int inv_sorted(const Inventory *inv, int out[MAX_PRODUCTS]) {
    int n = 0;
    inorder(inv, inv->root, out, &n);
    return n;
}

int inv_parse(const char *text, int *out) {
    char *end;
    long n;
    errno = 0;
    n = strtol(text, &end, 10);
    if (end == text || *end || errno || n < -2147483647L || n > 2147483647L) return 0;
    *out = (int)n;
    return 1;
}

int inv_save(const Inventory *inv, const char *path) {
    char temp[512];
    FILE *f;
    int i, ok = 1;
    if (strlen(path) + 5 > sizeof temp) return 0;
    snprintf(temp, sizeof temp, "%s.tmp", path);
    f = fopen(temp, "w");
    if (!f) return 0;
    if (fprintf(f, "INV1\n") < 0) ok = 0;
    for (i = 1; i <= inv->count; ++i) {
        const Product *p = &inv->products[i];
        if (fprintf(f, "%d|%s|%d\n", p->id, p->name, p->quantity) < 0) ok = 0;
    }
    if (fclose(f) != 0) ok = 0;
#ifdef _WIN32
    if (ok) ok = MoveFileExA(temp, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
#else
    if (ok) ok = rename(temp, path) == 0;
#endif
    if (!ok) remove(temp);
    return ok;
}

int inv_load(Inventory *inv, const char *path) {
    static Inventory loaded;
    FILE *f = fopen(path, "r");
    char line[160], *a, *b, *e;
    int id, quantity, ok = 1;
    if (!f) return 0;
    inv_init(&loaded);
    if (!fgets(line, sizeof line, f) || strcmp(line, "INV1\n")) ok = 0;
    while (ok && fgets(line, sizeof line, f)) {
        e = strchr(line, '\n');
        if (!e) { ok = 0; break; }
        *e = '\0';
        a = strchr(line, '|');
        if (!a) { ok = 0; break; }
        *a++ = '\0';
        b = strchr(a, '|');
        if (!b) { ok = 0; break; }
        *b++ = '\0';
        ok = inv_parse(line, &id) && inv_parse(b, &quantity) && inv_add(&loaded, id, a, quantity);
    }
    if (ferror(f)) ok = 0;
    fclose(f);
    if (ok) *inv = loaded;
    return ok;
}

void inv_seed(Inventory *inv) {
    inv_add(inv, 102, "Keyboard", 15);
    inv_add(inv, 101, "USB Cable", 30);
    inv_add(inv, 103, "Mouse", 8);
    inv_add(inv, 132, "Monitor", 4);
}
