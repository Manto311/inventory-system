#ifndef STORE_H_INCLUDED
#define STORE_H_INCLUDED
#include <stdbool.h>

typedef struct Batch{
    int id ;
    int qnt ;
    int ucst;
    struct Batch *next ;
}Batch;

typedef struct  Product{
    char id[16];
    char name[32] ;
    int price ;
    Batch *head ;
    Batch *tail ;
    struct Product *next ;
}Product;

typedef struct Promo{
    char A[16];
    char B[16];
    int n;
    int p;
    int active;
} Promo;
extern Promo promo;

typedef struct CartItem{
    char pid[16];
    int qnt;
    struct CartItem *next;
}CartItem;

typedef struct Cart{
    char id[16];
    CartItem *head;
    struct Cart *next;
}Cart;

//product
extern Product *product_head;
extern int next_batch_id, revenue, cogs , gift_cost;
void topromo(char *a, char*b, int n, int p);
Product *find_product(const char *pid);
Product *new_product(const char *id,const char *name);
void add_batch(Product *p, int qnt, int ucst);
void load_add_batch(Product *p, int batch_id, int qnt, int ucst);
int find_total_stock(Product *p);
void query_product(const char *pid);
void price_product(const char *pid, int price);
void report_product();
void free_first_batch(Product *p);
void free_first_product(Product *p);
void free_all();

//cart
extern Cart *cart_head ;
void new_cart(const char *cid);
Cart *find_cart(char *cid);
CartItem *find_item(char *pid, Cart *cart);
CartItem *add_new_item(char *pid, int qnt,Cart *cart);
void add_cart(char *cid, char *pid, int qnt);
void free_first_item(Cart *cart);
void free_cart(Cart *cart);
bool ispromo(CartItem *item, Cart *cart);
int count_price (Cart *cart);
int take_stock_count_cost(Cart *cart);
void checkout_cart(char *cid);

//file
void strdel(char *line);
int import_file(const char *filename);
int save_file(const char *filename);
int load_file(const char *filename);
#endif // STORE_H_INCLUDED
