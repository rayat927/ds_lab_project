#ifndef INVENTORY_H
#define INVENTORY_H
#define MAX_PRODUCTS 200
#define HASH_SIZE 31
#define MAX_HISTORY 200
#define NAME_SIZE 48
#define MAX_STOCK 1000000

typedef struct {
    int id, quantity;
    char name[NAME_SIZE];
    int next, left, right;
} Product;

typedef struct {
    int id, before, after;
} Change;

typedef struct {
    Product products[MAX_PRODUCTS + 1];
    int buckets[HASH_SIZE];
    int root, count;
    Change history[MAX_HISTORY];
    int top;
} Inventory;

void inv_init(Inventory *inv);
int inv_find(const Inventory *inv, int id);
int inv_add(Inventory *inv, int id, const char *name, int quantity);
int inv_update(Inventory *inv, int id, int delta);
int inv_undo(Inventory *inv);
int inv_sorted(const Inventory *inv, int out[MAX_PRODUCTS]);
int inv_parse(const char *text, int *out);
int inv_save(const Inventory *inv, const char *path);
int inv_load(Inventory *inv, const char *path);
void inv_seed(Inventory *inv);
#endif
