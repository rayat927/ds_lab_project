#include "../src/inventory.h"
#include <stdio.h>
#include <stdlib.h>
static int checks;
#define CHECK(x) do { ++checks; if (!(x)) { fprintf(stderr,"FAIL line %d: %s\n",__LINE__,#x); exit(1); } } while (0)
int main(void) {
    static Inventory a, b;
    int order[MAX_PRODUCTS], i, n;
    FILE *f;
    inv_init(&a);
    CHECK(!inv_find(&a,1)); CHECK(!inv_undo(&a)); CHECK(inv_sorted(&a,order)==0);
    inv_seed(&a);
    CHECK(a.count==4); CHECK(inv_find(&a,101)); CHECK(inv_find(&a,132));
    CHECK(a.buckets[101 % HASH_SIZE]==inv_find(&a,132));
    CHECK(a.products[inv_find(&a,132)].next==inv_find(&a,101));
    CHECK(inv_sorted(&a,order)==4); CHECK(a.products[order[0]].id==101); CHECK(a.products[order[3]].id==132);
    CHECK(!inv_add(&a,101,"duplicate",0)); CHECK(!inv_add(&a,0,"bad",0)); CHECK(!inv_add(&a,1,"",0)); CHECK(!inv_add(&a,1,"a|b",0)); CHECK(!inv_add(&a,1,"a",-1));
    CHECK(!inv_update(&a,999,1)); CHECK(!inv_update(&a,101,-31)); CHECK(!inv_update(&a,101,0)); CHECK(!inv_update(&a,101,MAX_STOCK));
    CHECK(inv_update(&a,101,10)); CHECK(inv_update(&a,102,-3)); CHECK(a.top==2); CHECK(a.products[inv_find(&a,101)].quantity==40);
    CHECK(inv_undo(&a)); CHECK(a.products[inv_find(&a,102)].quantity==15); CHECK(inv_undo(&a)); CHECK(a.products[inv_find(&a,101)].quantity==30); CHECK(!inv_undo(&a));
    CHECK(inv_update(&a,132,-4)); CHECK(a.products[inv_find(&a,132)].quantity==0);
    CHECK(inv_save(&a,"test_inventory.tmpdata")); inv_init(&b); CHECK(inv_load(&b,"test_inventory.tmpdata")); CHECK(b.count==4); CHECK(b.top==0); CHECK(b.products[inv_find(&b,132)].quantity==0);
    f=fopen("test_inventory.tmpdata","w"); CHECK(f!=NULL); fputs("INV1\n1|Name|2\n1|Duplicate|3\n",f); fclose(f);
    CHECK(!inv_load(&b,"test_inventory.tmpdata")); CHECK(b.count==4); remove("test_inventory.tmpdata");
    CHECK(inv_parse("123",&n)&&n==123); CHECK(!inv_parse("12x",&n)); CHECK(!inv_parse("",&n)); CHECK(!inv_parse("99999999999999",&n));
    inv_init(&a);
    for(i=1;i<=MAX_PRODUCTS;++i) CHECK(inv_add(&a,i,"Item",0));
    CHECK(!inv_add(&a,MAX_PRODUCTS+1,"Full",0)); CHECK(inv_sorted(&a,order)==MAX_PRODUCTS);
    for(i=0;i<MAX_PRODUCTS;++i) CHECK(a.products[order[i]].id==i+1);
    for(i=0;i<MAX_HISTORY;++i) CHECK(inv_update(&a,1,1));
    CHECK(!inv_update(&a,1,1)); CHECK(a.products[1].quantity==MAX_HISTORY);
    for(i=0;i<MAX_HISTORY;++i) CHECK(inv_undo(&a));
    CHECK(a.products[1].quantity==0); CHECK(!inv_undo(&a));
    printf("PASS: %d checks\n",checks); return 0;
}
